# Batch 1 Risk Register
Inherits master register (`..\..\00_Master\Technical_Risk_Register.md` — RISK-001..010 all apply to this batch). Batch-specific additions:

| ID | Risk | Mitigation | Status |
|---|---|---|---|
| B1-RISK-01 | Ring-toss assist ramp could feel patronizing or, if broken, soft-lock the festival chain | Assist widens per miss AND rolling 30 s window resets — mathematically guaranteed completion; playtest tuning item flagged for engine phase | OPEN |
| B1-RISK-02 | Veronica leash failsafe (HY_C01_050) must never visibly "refuse" to reach Will (breaks dread) | Leash radius tuned beyond player sightline arcs; re-prompt at 25 s masks the loop | OPEN |
| B1-RISK-03 | Timer pins vs. real-time drift: slow players see the HUD interpolate below a pin value before the trigger | Pins clamp upward silently (PinInfectionTimer accepts any value); max observed drift bounded by corridor length ≈ 90 s — within canon plausibility ("timer blinked") | MITIGATED (design) |
| B1-RISK-04 | Child-peril content (CS_C01_030) mis-framed by a future animator | Framing laws written into the script as binding; frame-audit tests T-C01-008/012/015/018 include staging asserts | OPEN |
| B1-RISK-05 | Crawl fail-state death (T-C01-017) is the chapter's only death — players may never see retry flow | Death/retry also reachable from debug in dev builds; acceptance test exercises it explicitly | OPEN |
