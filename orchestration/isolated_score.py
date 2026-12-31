"""Compile one proposed translation unit in an offline Bubblewrap process."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import fresh
import permute
from agents import ROOT


def sandbox_prefix(folder):
    # Keep paths identical inside and outside so generated reports stay usable.
    args = ["bwrap", "--unshare-all", "--die-with-parent", "--new-session",
            "--clearenv", "--setenv", "PATH", "/usr/bin", "--setenv", "HOME", "/tmp",
            "--ro-bind", "/usr", "/usr", "--symlink", "usr/lib64", "/lib64",
            "--symlink", "usr/lib", "/lib", "--symlink", "usr/bin", "/bin",
            "--proc", "/proc", "--dev", "/dev", "--tmpfs", "/tmp"]
    for name in ("tools", "decomp/include", ".tools/msvc9", ".tools/decomp", ".tools/llvm-mingw",
                 "Spintires/Game.dll", "Spintires/SpinTires.exe"):
        source = ROOT / name
        args.extend(["--ro-bind", str(source), str(source)])
    for module in ("SpinTires.exe", "Game.dll"):
        index = ROOT / "analysis" / module / "functions.tsv"
        if index.exists():
            args.extend(["--ro-bind", str(index), str(index)])
    for source in (ROOT / "orchestration").glob("*.py"):
        args.extend(["--ro-bind", str(source), str(source)])
    return args + ["--bind", str(folder), str(folder), "--chdir", str(folder)]


def command(folder):
    return sandbox_prefix(folder) + ["/usr/bin/python3", "-B", str(Path(__file__).resolve())]


def preflight():
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(command(Path(tmp)) + ["--check"], check=True, timeout=15)


class Rejected(ValueError):
    """The proposal failed validation or compilation in the sandbox."""


def score(folder):
    output = Path(tempfile.mkdtemp(prefix="score-", dir=folder))
    for name in ("task.json", "reply.txt"):
        shutil.copyfile(folder / name, output / name)
    with (folder / "compile.log").open("w") as log:
        result = subprocess.run(command(output), timeout=120, stdout=log, stderr=subprocess.STDOUT)
        if result.returncode == 42:
            raise Rejected(f"Rejected proposal, see {folder / 'compile.log'}")
        result.check_returncode()
    return output


def compile_reply(folder):
    task = json.loads((folder / "task.json").read_text())
    sizes = {int(va, 16): size for va, size in task["targets"].items()}
    unit = task["unit"]
    text = (folder / "reply.txt").read_text().strip()
    if text.startswith(("```cpp\n", "```c++\n", "```\n")) and text.endswith("```"):
        text = text.split("\n", 1)[1][:-3]
    if len(text) > 65536:
        raise ValueError("Oversized source")
    path = folder / "proposal.cpp"
    path.write_text(text + "\n")
    baseline = fresh.score(folder, unit, sizes, path, fix=True)
    permute.attempt(folder, unit["name"], baseline)
    if (folder / "candidate.cpp").exists():
        fresh.score(folder / "best", unit, sizes, folder / "candidate.cpp")


if __name__ == "__main__":
    if sys.argv[1:] == ["--check"]:
        if fresh.decomp_build.detect_compiler()[0] != "msvc9":
            sys.exit("MSVC9 required")
    elif sys.argv[1:] == ["--verify"]:
        task = json.loads(Path("task.json").read_text())
        sizes = {int(va, 16): size for va, size in task["targets"].items()}
        fresh.score(Path.cwd(), task["unit"], sizes, Path("candidate.cpp"))
    elif sys.argv[1:] == ["--gate"]:
        subprocess.run([sys.executable, "tools/byte_gate.py"], check=True)
    else:
        try:
            compile_reply(Path.cwd())
        except (ValueError, subprocess.CalledProcessError) as error:
            print(error, file=sys.stderr)
            sys.exit(42)
