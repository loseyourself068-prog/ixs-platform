#!/usr/bin/env python3
"""Small CMake/CTest front-end for the IXS developer SDK."""
from __future__ import annotations
import argparse
import pathlib
import shutil
import subprocess
import sys

SDK_DIR = pathlib.Path(__file__).resolve().parents[1]
PROJECT_DIR = SDK_DIR.parent
DEFAULT_BUILD = PROJECT_DIR / "build-sdk"

def run(command: list[str], cwd: pathlib.Path = PROJECT_DIR) -> int:
    print("$", " ".join(str(x) for x in command), flush=True)
    return subprocess.call(command, cwd=cwd)

def main() -> int:
    parser = argparse.ArgumentParser(description="IXS SDK build helper")
    parser.add_argument("command", choices=("doctor", "configure", "build", "test", "install"))
    parser.add_argument("--build-dir", type=pathlib.Path, default=DEFAULT_BUILD)
    parser.add_argument("--prefix", type=pathlib.Path, default=PROJECT_DIR / "sdk-install")
    parser.add_argument("--config", default="Release")
    parser.add_argument("--jobs", type=int, default=None)
    args = parser.parse_args()

    cmake = shutil.which("cmake")
    cxx = shutil.which("c++") or shutil.which("clang++") or shutil.which("g++")
    cc = shutil.which("cc") or shutil.which("clang") or shutil.which("gcc")
    if args.command == "doctor":
        for name, value in (("cmake", cmake), ("C compiler", cc), ("C++ compiler", cxx),
                            ("OpenSSL", "required by CMake find_package(OpenSSL)")):
            print(f"{name}: {value or 'NOT FOUND'}")
        return 0 if cmake and cxx and cc else 2
    if not cmake:
        print("error: CMake was not found on PATH", file=sys.stderr)
        return 2

    build_dir = args.build_dir.resolve()
    if args.command == "configure":
        return run([cmake, "-S", str(PROJECT_DIR), "-B", str(build_dir),
                    f"-DCMAKE_BUILD_TYPE={args.config}", "-DIXS_BUILD_TOOLS=ON",
                    "-DIXS_BUILD_TESTS=ON"])
    if args.command == "build":
        command = [cmake, "--build", str(build_dir)]
        if args.jobs:
            command += ["--parallel", str(args.jobs)]
        return run(command)
    if args.command == "test":
        return run(["ctest", "--test-dir", str(build_dir), "--output-on-failure"])
    if args.command == "install":
        return run([cmake, "--install", str(build_dir), "--prefix", str(args.prefix.resolve())])
    return 2

if __name__ == "__main__":
    raise SystemExit(main())
