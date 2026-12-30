"""Client for the shared coordinator. Credentials and recovery records stay local."""
import argparse
import json
from pathlib import Path
import ssl
import urllib.error
import urllib.request
from urllib.parse import urlsplit

import coordinator


class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *args):
        return None


class Remote:
    def __init__(self, path):
        path = Path(path).resolve()
        self.path = path
        if path.stat().st_mode & 0o077:
            raise ValueError("Protect the profile with chmod 600")
        cfg = json.loads(path.read_text())
        self.base = cfg["url"].rstrip("/")
        parsed = urlsplit(self.base)
        if (parsed.scheme != "https" or not parsed.hostname or parsed.username is not None
                or parsed.path or parsed.query or parsed.fragment):
            raise ValueError("Expected an HTTPS origin")
        self.role = cfg["role"]
        self.name = cfg["name"]
        self.token = cfg["token"]
        self.records = path.parent / (path.name + ".attempts")
        self.job = None
        context = ssl.create_default_context(cafile=cfg.get("ca"))
        self.http = urllib.request.build_opener(NoRedirect(), urllib.request.HTTPSHandler(context=context))

    def call(self, action, **data):
        req = urllib.request.Request(self.base + "/v1/" + action,
                                     data=json.dumps(data, allow_nan=False).encode(),
                                     headers={"Content-Type": "application/json"})
        req.add_unredirected_header("Authorization", "Bearer " + self.token)
        with self.http.open(req, timeout=15) as response:
            return json.load(response)

    def claim(self, max_active=1):
        data = {"max_active": max_active} if max_active != 1 else {}
        self.job = self.call("claim", **data)
        return self.job

    def record(self):
        receipt = self.job["receipt"]
        if len(receipt) != 32 or any(c not in "0123456789abcdef" for c in receipt):
            raise ValueError("Invalid receipt")
        return self.records / (receipt + ".json")

    def bind(self, folder, session):
        self.records.mkdir(mode=0o700, exist_ok=True)
        with self.record().open("x") as f:
            json.dump(dict(folder=str(folder.resolve()), session=session), f)

    def resume(self, attempt):
        self.job = self.call("active", attempt=attempt)
        if not self.job or self.job["attempt"] != attempt:
            raise ValueError("No matching active claim")
        local = json.loads(self.record().read_text())
        return dict(local, manifest=json.dumps(self.job["manifest"]))

    def finish(self, attempt, reason, usage=None, folder=None):
        if self.job["attempt"] != attempt:
            raise ValueError("Wrong attempt")
        report = None
        if folder is not None:
            report = coordinator.read_report(folder)
            # Omit local paths, raw instruction differences and Albedo IDs.
            report["triage"] = {key: {k: v for k, v in item.items() if k in ("hint", "address")}
                                for key, item in report["triage"].items()}
        if usage is not None:
            usage = {k: v for k, v in usage.items() if k != "session"}
        return self.call("finish", attempt=attempt, receipt=self.job["receipt"], stopped=True,
                         reason=reason, usage=usage, report=report)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("profile", type=Path)
    commands = parser.add_subparsers(dest="action", required=True)
    enqueue = commands.add_parser("enqueue")
    enqueue.add_argument("manifest", type=Path)
    enqueue.add_argument("--file", action="append", default=[])
    commands.add_parser("active")
    commands.add_parser("requeue").add_argument("task", type=int)
    block = commands.add_parser("block")
    block.add_argument("attempt", type=int)
    block.add_argument("--stopped", action="store_true", required=True)
    block.add_argument("--reason", required=True)
    args = parser.parse_args()
    client = Remote(args.profile)
    if args.action == "enqueue":
        result = client.call("enqueue", manifest=json.loads(args.manifest.read_text()), files=args.file)
    elif args.action == "block":
        client.job = client.call("active", attempt=args.attempt)
        if not client.job:
            raise ValueError("No active claim")
        result = client.finish(args.attempt, args.reason)
    elif args.action == "requeue":
        result = client.call("requeue", task=args.task)
    else:
        try:
            result = client.call("active", all=True)
        except urllib.error.HTTPError as exc:
            if exc.code != 409:
                raise
            result = client.call("active")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
