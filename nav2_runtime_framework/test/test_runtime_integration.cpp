#include "nav2_runtime_framework/runtime.hpp"
#include <cassert>
#include <fstream>
#include <string>

using namespace nav2_runtime_framework;

int main()
{
  // Planner boundary: monotonic sample and causal timeout event.
  LatencyMonitor planner(8);
  planner.observe(12.0);
  planner.observe(31.0, true, "costmap_update");
  assert(planner.stats().n == 2 && planner.stats().causes.at("costmap_update") == 1);

  // Costmap/observation boundary: message time, receive cadence, and ordering.
  FreshnessMonitor sensor(100.0, 50.0);
  sensor.observe(1000, 1020, false, false, 5000);
  const auto stale = sensor.observe(990, 1120, true, true, 5105);
  assert(stale.out_of_order && stale.tf_error && stale.map_stale && stale.gap);

  // Planner delivery boundary: quality hysteresis, cooldown, then forced goal update.
  Path old_path{{{0, 0}, {1, 0}}}, candidate{{{0, 0}, {1, 1}}};
  PathSwitcher switcher(.1, .01, 100.0);
  assert(switcher.should_switch(old_path, candidate, 1, 2, 0));
  assert(!switcher.should_switch(old_path, candidate, 1, 2, 50));
  assert(switcher.should_switch(old_path, candidate, 1, 2, 101));
  assert(switcher.should_switch(old_path, candidate, 0, 0, 102, false, true));

  // Controller boundary: oscillating motion is distinct from a simple turn.
  OscillationDetector motion(6);
  motion.observe(1, 0); motion.observe(-1, 0); motion.observe(1, 0);
  assert(motion.observe(-1, 0) == MotionClass::OSCILLATING);

  // Recovery boundary: cumulative budget and reset on a new lifecycle.
  RecoveryBudget recovery(10);
  recovery.record(6, false);
  assert(!recovery.allow(5));
  recovery.reset();
  assert(recovery.used() == 0 && recovery.failures() == 0);

  // Action lifecycle boundary: a delayed result from the old generation is stale.
  GoalGuard goals;
  const auto old_generation = goals.start();
  const auto new_generation = goals.start();
  assert(!goals.accepts(old_generation) && goals.accepts(new_generation));

  // Bounded replay boundary: verify output is valid JSONL and retains drop accounting.
  EventLog events(3);
  events.add({new_generation, new_generation, "planner.timeout", "costmap_update", 10});
  events.add({new_generation, new_generation, "path.switched", "goal_update", 20});
  events.add({new_generation, new_generation, "motion.oscillating", "direction_reversal", 30});
  events.add({new_generation, new_generation, "recovery.exhausted", "budget", 40});
  assert(events.size() == 3 && events.dropped() == 1);
  assert(events.write_jsonl("runtime_integration_events.jsonl"));
  std::ifstream replay("runtime_integration_events.jsonl");
  std::string line; unsigned lines = 0;
  while (std::getline(replay, line)) { assert(line.find("generation") != std::string::npos); ++lines; }
  assert(lines == 3);
}
