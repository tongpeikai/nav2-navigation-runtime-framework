# Nav2 Navigation Runtime Framework

[![Core and Jazzy overlay CI](https://github.com/tongpeikai/nav2-navigation-runtime-framework/actions/workflows/runtime_framework_ci.yml/badge.svg)](https://github.com/tongpeikai/nav2-navigation-runtime-framework/actions/workflows/runtime_framework_ci.yml)

An engineering-focused runtime governance layer for Nav2 Jazzy. The project preserves the upstream Nav2 source layout and license while adding a clearly separated `nav2_runtime_framework` module and small integrations at the Planner Server, Controller Server, Costmap, and Behavior Tree recovery boundaries.

## Project Overview

The framework provides bounded runtime diagnostics and safety policies for navigation tasks. It is designed for local, reproducible engineering validation: no training, dataset, simulator, visualization tool, or physical robot is required.

All enhancements are opt-in. `runtime_framework.enabled` defaults to `false`, and the normal Nav2 behavior remains the compatibility path when the switch is disabled.

## Key Contributions

1. **Latency and timeout attribution** — monotonic phase samples, bounded histograms, percentile clamping, cycle timeout checks, and planner/map-wait/controller cause counters.
2. **Multi-source freshness diagnosis** — message timestamp age is separated from monotonic receive cadence, with expiry, out-of-order, interruption, recovery, TF, and map-state diagnostics.
3. **Adaptive path switching** — geometry comparison supports different sample counts, coordinate-frame invalidation, quality hysteresis, cooldown, goal-change, and required-replan bypasses.
4. **Motion oscillation detection** — bounded time-and-count windows distinguish normal motion, rotation, low speed, stall, and direction-reversal oscillation; reset is explicit for lifecycle/goal changes.
5. **Recovery budget** — cumulative elapsed recovery time is enforced, budget exhaustion is queryable, and exponential retry backoff becomes an actual next-allowed time.
6. **Task-generation consistency** — atomic goal generations invalidate cancelled/superseded asynchronous results; delayed-result tests cover old and cancelled generations.
7. **Bounded event record/replay** — mutex-protected ring storage enforces both event-count and byte limits, tracks drops, escapes JSON, and reports write failures.

## System Architecture

```mermaid
flowchart LR
  P[Planner Server] --> L[Latency module]
  C[Controller Server] --> L
  O[ObservationBuffer / Costmap] --> F[Freshness module]
  P --> G[Goal generation]
  C --> S[Path switching]
  C --> M[Motion window]
  R[RecoveryNode] --> B[Recovery budget]
  L --> E[Bounded EventLog]
  F --> E
  G --> E
  S --> E
  M --> E
  B --> E
  E --> X[CSV / JSONL offline replay]
```

The independent implementation is under `nav2_runtime_framework/include/nav2_runtime_framework/`; the upstream Nav2 packages retain their original headers, source, copyright notices, and Apache-2.0 license headers.

## Performance & Benchmark Results

The checked-in benchmark is produced by the compiled `runtime_framework_benchmark` C++ executable, not by a formula or preset performance table. A local Release run produced:

| Measurement | Observed value |
|---|---:|
| Runtime-enabled governance loop (1,000 samples) | 0.041262 ms |
| Runtime-disabled bypass loop, same inputs | 0.001892 ms |
| Freshness expiry detections | 5 |
| Candidate path switches | 20 |
| Recovery time consumed | 355 ms |
| Recovery budget exhausted | true |
| Event storage bytes | 1,540 bytes |

The enabled and disabled rows use the same input count; the disabled group bypasses all governance objects. These are small deterministic inputs executed by real C++ modules on WSL2 Ubuntu 24.04; they are not robot or simulator measurements. Raw CSV/JSON is in [`nav2_runtime_framework/results/`](nav2_runtime_framework/results/), with methodology in [`docs/benchmark-report.md`](nav2_runtime_framework/docs/benchmark-report.md).

## Build & Quick Start

Core-only build:

```bash
cmake -S nav2_runtime_framework -B build/runtime_framework -DCMAKE_BUILD_TYPE=Release
cmake --build build/runtime_framework --parallel 2
ctest --test-dir build/runtime_framework --output-on-failure
python3 nav2_runtime_framework/scripts/benchmark.py --binary build/runtime_framework/runtime_framework_benchmark
```

ROS 2 Jazzy overlay:

```bash
source /opt/ros/jazzy/setup.bash
colcon build --symlink-install --parallel-workers 2 \
  --cmake-args -DBUILD_TESTING=OFF \
  --packages-select nav2_runtime_framework nav2_behavior_tree \
    nav2_costmap_2d nav2_controller nav2_planner
source install/local_setup.bash
ros2 run nav2_planner planner_server --ros-args -p runtime_framework.enabled:=true
```

## Testing & Validation

Release validation covers Release-mode checks that remain active without `assert`, 2/2 core tests, the C++ benchmark, local-overlay executable path checks, Planner/Controller runtime parameter queries, lifecycle startup, and Costmap child construction. See [`nav2_runtime_framework/docs/validation.md`](nav2_runtime_framework/docs/validation.md).

## Repository Structure

```text
nav2_runtime_framework/   independent runtime modules, tests, benchmark, reports
nav2_planner/              upstream Planner Server + runtime integration
nav2_controller/           upstream Controller Server + runtime integration
nav2_costmap_2d/           upstream Costmap/ObservationBuffer + freshness integration
nav2_behavior_tree/        upstream RecoveryNode + recovery-budget integration
docs/                      project-level validation and architecture material
.github/workflows/         targeted core and ROS 2 Jazzy CI
```

## Upstream Attribution & License

This project is a local engineering extension of [Nav2](https://github.com/ros-navigation/navigation2), built against the Jazzy source version present in this repository. Upstream source files retain their copyright and Apache License 2.0 notices. The independent framework code is also released under Apache-2.0; see [`LICENSE`](LICENSE). No upstream functionality is claimed as a personal contribution.
