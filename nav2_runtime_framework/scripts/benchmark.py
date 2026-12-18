#!/usr/bin/env python3
"""Run the compiled C++ runtime benchmark and preserve its raw output."""
import argparse
import pathlib
import subprocess

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output-dir", default="nav2_runtime_framework/results")
    parser.add_argument("--binary", default=None)
    args = parser.parse_args()
    root = pathlib.Path(__file__).resolve().parents[2]
    out = pathlib.Path(args.output_dir)
    if not out.is_absolute(): out = root / out
    out.mkdir(parents=True, exist_ok=True)
    candidates = [args.binary] if args.binary else []
    candidates += [root / "build" / "runtime_framework" / "runtime_framework_benchmark",
                   root / "build" / "nav2_runtime_framework" / "runtime_framework_benchmark",
                   root / "build" / "runtime_framework_release" / "runtime_framework_benchmark"]
    binary = next((pathlib.Path(x) for x in candidates if x and pathlib.Path(x).exists()), None)
    if binary is None:
        raise SystemExit("compiled runtime_framework_benchmark not found; build the CMake target first")
    subprocess.run([str(binary), "--csv", str(out / "runtime_benchmark.csv"), "--json", str(out / "runtime_benchmark.json")], check=True)
    print((out / "runtime_benchmark.json").read_text())

if __name__ == "__main__": main()
