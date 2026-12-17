# Benchmark report

The benchmark is deterministic and intentionally small. It writes the raw 100-row CSV and JSON summary under `results/`. It measures the core governance data path only; it is not a robot benchmark.

The generated summary reports planner/controller percentiles, maximum synthetic message age, classified oscillation cases, and the fixed two-event memory footprint. Re-run the script to reproduce the exact values. ROS-level latency and timeout attribution remain pending until a Jazzy environment with `ros2` and `colcon` is available.
