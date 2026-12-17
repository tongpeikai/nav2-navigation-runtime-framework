# Architecture

```mermaid
flowchart LR
  P[Planner Server boundary] --> L[LatencyMonitor]
  C[Controller Server boundary] --> L
  O[Costmap / observation callback] --> F[FreshnessMonitor]
  P --> S[PathSwitcher]
  C --> M[OscillationDetector]
  R[RecoveryNode boundary] --> B[RecoveryBudget]
  A[Action lifecycle] --> G[GoalGuard]
  L-->E[Bounded EventLog];F-->E;S-->E;M-->E;B-->E;G-->E
  E-->X[offline CSV/JSON replay]
```

The framework is a small policy layer. It records monotonic execution measurements separately from message timestamps, and does not alter Nav2's planner, controller collision checking, action server, or BT recovery semantics. Every policy is opt-in and bounded by capacity/time budgets.
