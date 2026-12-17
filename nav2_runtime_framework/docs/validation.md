# Validation

`runtime_framework_tests` covers histogram eviction and percentiles, timeout causes, out-of-order and gap detection, path hysteresis/cooldown bypass, all motion classes, recovery reset/backoff/budget, stale goal generations, and ring-buffer drop accounting. `runtime_framework_integration_test` executes a deterministic planner → sensor → path → controller → recovery → action-generation → JSONL replay chain.

Run without ROS 2:

```sh
cmake -S nav2_runtime_framework -B build/runtime_framework
cmake --build build/runtime_framework -j2
ctest --test-dir build/runtime_framework --output-on-failure
python3 nav2_runtime_framework/scripts/benchmark.py
python3 nav2_runtime_framework/scripts/replay.py nav2_runtime_framework/results/runtime_raw.csv
```

The current host has no `ros2` or `colcon` executable, so ROS component/integration validation is **BLOCKED/NOT RUN**, not PASS. No robot or simulator claim is made.

WSL2 Ubuntu 24.04 was checked for an official Jazzy apt source and `/opt/ros/jazzy`; neither exists. Installing `ros-jazzy-ros-base` could not be performed because the WSL user has no non-interactive sudo credentials. No Desktop installation or unbounded download was attempted.
