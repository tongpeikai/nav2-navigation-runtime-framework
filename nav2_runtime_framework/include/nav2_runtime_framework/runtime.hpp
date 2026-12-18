#pragma once
#include "nav2_runtime_framework/latency.hpp"
#include "nav2_runtime_framework/freshness.hpp"
#include "nav2_runtime_framework/path_switcher.hpp"
#include "nav2_runtime_framework/oscillation.hpp"
#include "nav2_runtime_framework/recovery_budget.hpp"
#include "nav2_runtime_framework/goal_guard.hpp"
#include "nav2_runtime_framework/event_log.hpp"
namespace nav2_runtime_framework { struct Stats { uint64_t n{},timeouts{},out_of_order{},gap_anomalies{}; }; }
