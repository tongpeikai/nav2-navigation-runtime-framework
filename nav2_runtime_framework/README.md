# Nav2 Navigation Runtime Framework

Lightweight, default-off runtime governance primitives for Nav2 Jazzy: monotonic latency attribution, multi-source freshness diagnostics, adaptive path switching, motion oscillation classification, recovery budgets, goal-generation guards, and bounded event replay.

The core library is dependency-free C++17 so it can be tested without ROS 2. Nav2 server integration is intentionally thin: instantiate the monitors in Planner/Controller/Costmap/BT lifecycle owners and call them at the existing execution boundaries; they never replace Nav2 collision checking, action cancellation, or RecoveryNode semantics. Parameters should be prefixed `runtime_framework.*` and default to `false`.

This repository preserves the upstream license and attribution in `../LICENSE`. No robot, simulator, training, or large dataset is required.
