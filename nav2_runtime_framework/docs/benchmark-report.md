# Benchmark report

The benchmark is deterministic and intentionally small. It writes the raw 100-row CSV and JSON summary under `results/`. It measures the core governance data path only; it is not a robot benchmark.

The current checked-in summary is:

| Measurement | Result |
|---|---:|
| Samples | 100 |
| Planner P50 / P95 | 11 / 14 ms |
| Controller P95 | 8 ms |
| Maximum message age | 30 ms |
| Out-of-order cases | 2 |
| Oscillation cases | 20 |
| Path switches | 2 |
| Recovery attempt P95 | 70 ms |
| Stale-goal rejections | 10 |
| Two-event ring footprint | 192 bytes |

These are deterministic synthetic core measurements produced by the local script, not robot measurements. Re-run the script to reproduce them. In addition,
the Jazzy overlay was built and the locally modified planner/controller
executables were launched in a no-GUI smoke test. Both live nodes reported the
runtime switch as enabled; startup and parameter-query evidence is recorded in
`results/ros_component_runtime.txt`. The CSV values above remain deterministic
policy-input measurements, while process startup is an actual ROS 2 runtime
observation and is intentionally not mixed into the synthetic latency sample.

## Actual local ROS startup comparison

Each locally built server was launched twice with the runtime switch disabled
and twice enabled. The value is wall-clock time from `ros2 run` process
creation until the first lifecycle/creation log line. It is process-start
timing on WSL2, not planner or controller action latency and not robot
performance.

| Component | Off mean | On mean | Runs |
|---|---:|---:|---:|
| Planner Server | 1278.88 ms | 804.90 ms | 2 + 2 |
| Controller Server | 875.73 ms | 859.55 ms | 2 + 2 |

Raw values are in `results/ros_startup_comparison.csv`. The small sample is
reported for reproducibility and is not interpreted as a performance gain.
