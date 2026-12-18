# Nav2 Navigation Runtime Framework

An engineering-focused runtime governance layer for Nav2 Jazzy. It adds bounded observability and safety policies at existing Planner Server, Controller Server, Costmap ObservationBuffer, and Behavior Tree RecoveryNode boundaries. The design is intentionally small: no training, large dataset, simulator, or robot is required.

## What is added

1. Monotonic planner/controller phase timing, bounded samples, percentiles, timeout causes, and timeout rate.
2. Observation freshness diagnostics separating message-time age from monotonic receive intervals, with ordering, gap, map and TF flags.
3. Candidate path geometry/quality comparison with hysteresis and cooldown. Goal changes and forced replacement bypass suppression; Nav2 collision checking remains authoritative.
4. Fixed-window motion classification for normal movement, rotation, low speed, stall, and oscillation.
5. Optional cumulative recovery time budget with retry accounting, exponential backoff metadata, reset on halt, and budget exhaustion.
6. Goal-generation guards around planner/controller result commitment so stale asynchronous results cannot complete a newer task.
7. Fixed-capacity event storage with goal/generation correlation, bounded memory, drop accounting, and a Python offline replay CLI.

All seven policies are opt-in. `runtime_framework.enabled` defaults to `false`; `runtime_budget_ms` defaults to `0`. Set `runtime_framework.event_log_path` on Planner/Controller to write the bounded in-memory events as JSONL during shutdown. With the switches off, the modified Nav2 paths do not alter planning, control, collision checking, cancellation, or recovery behavior.

## Layout and verification

- `include/` and `src/`: dependency-light C++17 policy implementation.
- `test/`: deterministic boundary and eviction tests.
- `scripts/benchmark.py`: writes reproducible raw CSV and JSON summary.
- `scripts/replay.py`: summarizes CSV captures or prints a chronological JSONL event timeline.
- `docs/architecture.md`, `docs/validation.md`, `docs/benchmark-report.md`: design and evidence.

Standalone verification:

```bash
cmake -S nav2_runtime_framework -B build/runtime_framework
cmake --build build/runtime_framework -j2
ctest --test-dir build/runtime_framework --output-on-failure
python3 nav2_runtime_framework/scripts/benchmark.py
python3 nav2_runtime_framework/scripts/replay.py nav2_runtime_framework/results/runtime_raw.csv
```

The checked-in benchmark is deterministic synthetic core data, not robot data.
The local WSL2 Jazzy overlay has also been built with two workers and smoke
launched the locally modified planner and controller servers. Their runtime
switches were queried successfully while live, and both costmap child nodes
were constructed. See `docs/validation.md` and
`results/ros_component_runtime.txt`. This is a no-GUI component/lifecycle
smoke test, not a physical robot or simulator result.

The release check also contains a small real WSL2 startup on/off comparison in
`results/ros_startup_comparison.csv`; it is explicitly process-start timing,
not navigation action latency.

The upstream license and attribution are retained in `../LICENSE`. No GitHub repository or remote release is created by this project.
