#!/usr/bin/env python3
"""Analyze bounded runtime CSV/JSONL captures without ROS 2."""
import argparse, csv, json, sys

def main():
    ap = argparse.ArgumentParser(description="Nav2 Runtime Framework offline replay")
    ap.add_argument("capture", help="runtime_raw.csv or JSONL event capture")
    args = ap.parse_args()
    if args.capture.endswith(".csv"):
        with open(args.capture, newline="") as f:
            rows = list(csv.DictReader(f))
        if not rows:
            print(json.dumps({"events": 0})); return
        result = {"events": len(rows), "planner_p95_ms": sorted(float(r["planner_ms"]) for r in rows)[int(.95*(len(rows)-1))],
                  "controller_p95_ms": sorted(float(r["controller_ms"]) for r in rows)[int(.95*(len(rows)-1))],
                  "oscillation_cases": sum(int(r.get("oscillation", 0)) for r in rows),
                  "path_switches": sum(int(r.get("path_switched", 0)) for r in rows),
                  "stale_goal_rejections": sum(int(r.get("goal_stale_rejected", 0)) for r in rows)}
    else:
        with open(args.capture) as f: events = [json.loads(line) for line in f if line.strip()]
        events.sort(key=lambda e: e.get("t_ms", 0))
        result = {"events": len(events), "dropped": 0, "timeline": events}
    print(json.dumps(result, indent=2))

if __name__ == "__main__": main()
