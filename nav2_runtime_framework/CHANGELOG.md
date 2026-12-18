# Changelog

## 1.1.1 - correctness maintenance

- Made the disabled benchmark group bypass governance objects while retaining identical input counts.
- Added real old-path invalidation, steady-clock oscillation timestamps, action cancellation generation invalidation, and running recovery-budget enforcement.
- Archived the v1.0 synthetic summary and refreshed raw benchmark documentation.

## 1.1.0 - engineering enhancement

- Split runtime governance into seven independently testable, mutex/atomic-aware modules.
- Added active timeout, freshness expiry/recovery, path invalidation, oscillation-window, recovery-budget, goal-cancel, and byte-bounded event tests.
- Replaced formula-generated benchmark output with a compiled C++ benchmark and raw CSV/JSON artifacts.
- Added root project README and clarified upstream attribution.

## 0.1.0 - local release check

- Added seven bounded, default-off runtime governance primitives.
- Added dependency-free C++ tests and deterministic benchmark artifacts.
- Added Jazzy overlay smoke evidence and a small local startup on/off timing
  comparison; no robot or simulator performance claim is made.
- Added targeted GitHub Actions CI for core tests and Jazzy overlay builds.
- Preserved upstream license and attribution documentation.
