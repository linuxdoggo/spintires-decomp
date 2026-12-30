"""Generate private server credentials and separate local profiles once."""
import argparse
import json
import os
from pathlib import Path
import secrets


def generate(directory, url, names):
    directory.mkdir(mode=0o700)
    users = {}
    for person in names:
        for role in ("worker", "research", "reader"):
            name = person if role == "worker" else person + "-" + role
            if name in users or not person.isascii() or not person.isalnum() or len(person) > 32:
                raise ValueError("Use distinct short alphanumeric names")
            users[name] = dict(role=role, token=secrets.token_urlsafe(32))
            profile = directory / (name + ".json")
            profile.touch(mode=0o600)
            profile.write_text(json.dumps(dict(url=url, name=name, **users[name])))
    # Parent is 0700. Mount only this file into the unprivileged container.
    server = directory / "server-keys.json"
    server.write_text(json.dumps(users))
    os.chmod(server, 0o444)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("url")
    parser.add_argument("names", nargs="+")
    args = parser.parse_args()
    generate(args.directory, args.url, args.names)
