"""Reproduce the local analysis and cross-build tools on Linux x86_64."""
import concurrent.futures
import hashlib
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
tools = root / ".tools"
cache = tools / "downloads"
packages = {
    "ghidra.zip": (
        "https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip",
        "2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67"),
    "jdk.tar.gz": (
        "https://github.com/adoptium/temurin25-binaries/releases/download/jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_linux_hotspot_25.0.5.1_2.tar.gz",
        "760f91b22c3efc9bd1b64ff950598231be82928cc807e30691a0e7a2995a62c0"),
    "node.tar.xz": (
        "https://nodejs.org/dist/v24.24.0/node-v24.24.0-linux-x64.tar.xz",
        "e18f625c59096773a08eabc889e41a9b44a265478ca3ad36441b66f8216dde17"),
    "llvm-mingw.tar.xz": (
        "https://github.com/mstorsjo/llvm-mingw/releases/download/20261215/llvm-mingw-20261215-ucrt-ubuntu-22.04-x86_64.tar.xz",
        "7f4e94c4c3a22644d55d161c15c3c0cb4aae2373a83af87e460bb8c0af7058be"),
    "sdl.tar.gz": (
        "https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-devel-3.4.22-mingw.tar.gz",
        "ae41d22d9ce52214e9d691415caaa1205d9e3eedd0a903a87b0202dba73975c0"),
}


def install(name):
    url, digest = packages[name]
    archive = cache / name
    dest = tools / name.split(".")[0]
    if (dest / ".installed").exists():
        return
    if not archive.exists():
        subprocess.run(["curl", "-fsSL", "--retry", "2", "-o", archive, url], check=True)
    with archive.open("rb") as f:
        if hashlib.file_digest(f, "sha256").hexdigest() != digest:
            raise RuntimeError(f"Incorrect SHA-256: {archive}")
    dest.mkdir(exist_ok=True)
    if name.endswith(".zip"):
        subprocess.run(["unzip", "-qo", archive, "-d", dest], check=True)
    else:
        subprocess.run(["tar", "-xf", archive, "--strip-components=1", "-C", dest], check=True)
    (dest / ".installed").touch()


if __name__ == "__main__":
    cache.mkdir(parents=True, exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        list(pool.map(install, packages))
    env = dict(os.environ, PATH=f"{tools}/node/bin:{os.environ['PATH']}")
    subprocess.run(["npm", "install", "--prefix", tools / "rea", "--ignore-scripts",
                    "--no-fund", "--no-audit", "rea-agents@7.2.0"], env=env, check=True)
    if not (tools / "python/cmake").is_dir():
        subprocess.run([sys.executable, "-m", "pip", "install", "--target", tools / "python",
                        "cmake==4.5.1", "ninja==1.13.2"], check=True)
    if not (tools / "elf/bin/patchelf").exists():
        subprocess.run([sys.executable, "-m", "pip", "install", "--target", tools / "elf",
                        "patchelf==0.19.3.0"], check=True)
