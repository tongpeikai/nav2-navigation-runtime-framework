# Validation

`runtime_framework_tests` covers histogram eviction and percentiles, timeout causes, out-of-order and gap detection, path hysteresis/cooldown bypass, all motion classes, recovery reset/backoff/budget, stale and cancelled goal generations, and ring-buffer drop accounting. `runtime_framework_integration_test` executes a deterministic planner → sensor → path → controller → recovery → action-generation → JSONL replay chain. Checks are explicit return-value checks rather than `assert`, so Release builds retain coverage.

The Release validation completed with 2/2 C++ tests passing. The compiled benchmark produced 0.041262 ms enabled-governance time and 0.001892 ms disabled-bypass time over the same 1,000 inputs, 5 expired samples, 20 path switches, 355 ms cumulative recovery time, an exhausted budget, 1,540 event bytes, and zero dropped events. These are measurements of the small deterministic C++ harness, not robot-performance claims.

Run without ROS 2:

```sh
cmake -S nav2_runtime_framework -B build/runtime_framework
cmake --build build/runtime_framework -j2
ctest --test-dir build/runtime_framework --output-on-failure
python3 nav2_runtime_framework/scripts/benchmark.py
python3 nav2_runtime_framework/scripts/replay.py nav2_runtime_framework/results/runtime_raw.csv
```

## ROS 2 Jazzy smoke integration

The target overlay was built in WSL2 Ubuntu 24.04 with ROS 2 Jazzy Base and
`--parallel-workers 2`. The final targeted build completed 5 selected packages, including
the locally modified `nav2_costmap_2d`, `nav2_behavior_tree`,
`nav2_controller`, and `nav2_planner` packages. `install/local_setup.bash`
resolved the modified executables and libraries before the test.

The no-GUI smoke test launched the local `planner_server` and
`controller_server` executables, observed their lifecycle-node and costmap
startup logs, and queried the opt-in parameter from each live node:

| Component | Runtime parameter query | Result |
|---|---|---|
| `/planner_server` | `runtime_framework.enabled = True` | PASS |
| `/controller_server` | `runtime_framework.enabled = True` | PASS |
| planner global costmap | constructed during planner startup | PASS |
| controller local costmap | constructed during controller startup | PASS |

The exact captured parameter evidence is in `results/ros_component_runtime.txt`.
This is a component/lifecycle smoke integration, not a robot, Gazebo, RViz, or
full navigation-success claim. The deterministic C++ integration test remains
the end-to-end policy/replay test; no physical robot data is claimed.
