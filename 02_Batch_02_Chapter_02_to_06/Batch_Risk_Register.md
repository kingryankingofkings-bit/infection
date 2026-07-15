# Batch 2 Risk Register

| ID | Risk | Likelihood | Impact | Mitigation | Status |
|---|---|---|---|---|---|
| R-B2-01 | UE5 still absent — all engine work remains specification-only; drift risk between spec and eventual implementation | Certain (current) | High | Specs written to micro-step determinism; version-sensitive items tagged `REQUIRES_VERSION_VERIFICATION`; first-action-on-engine list in Test_Results | OPEN (carries R-B1-01 forward) |
| R-B2-02 | Doppelganger voice treatment (tripled half-beat layers) may be unintelligible in mix | Medium | Medium | MetaSound patch spec includes dry-center fallback parameter; subtitle coverage 100% | OPEN |
| R-B2-03 | Mirror-fight AI (deterministic counters) could feel scripted-cheap rather than uncanny | Medium | Medium | Counter table data-driven for tuning; stinger cadence breaks pattern; fight is intentionally unwinnable — pacing auto-catch at 90 s caps frustration | OPEN |
| R-B2-04 | C05's 25-minute cutscene block (Syndicate) risks player disengagement in a game context | Medium | High | Manuscript-faithful (canon binding); mitigations within canon: pause-safe, per-sequence checkpointing of playback position, skip after first completion; Jonas scene provides tonal relief by design | ACCEPTED (canon) |
| R-B2-05 | Behemoth plating rig/material change mid-game invalidates C01–C05 animation/cinematic assets if applied retroactively | Low | High | State is additive and save-gated from CE_C06_BEHEMOTH_EXPRESSED; earlier chapters never load the state; persistence test T-C06-004 | MITIGATED |
| R-B2-06 | Aged Grace proxy (CHR_Grace_Older, one scene) is a full character asset for 2:40 of screen time | High (cost) | Low | Flagged EXT with reduced-fidelity budget (single lighting setup, no gameplay rig); shares base head topology with child Grace | OPEN |
| R-B2-07 | Two-Behemoth fight + destructibles is the first real perf pressure point | Medium | Medium | Pre-authored destruction states (no chaos sim), 4-character cap, T-C06-PERF-01 | OPEN |
| R-B2-08 | Verbatim-heavy cutscene docs could drift from `DT_Subtitles_*` tables when authored in-engine | Medium | Medium | Scripts declare themselves the source of truth; subtitle-table generation should be mechanical extraction, validated by comparison test | OPEN |
| R-B2-09 | The knob sequence, kill strings, and flag orders are canon facts spread across docs — future batch could contradict | Low | High | All such invariants asserted in named tests (T-C06-012 etc.) and mirrored in master ledgers | MITIGATED |

Carried forward from Batch 1: R-B1-01 (engine absent), R-B1-03 (proxy-vs-production asset honesty), R-B1-05 (single-developer bus factor on doc conventions) — statuses unchanged.
