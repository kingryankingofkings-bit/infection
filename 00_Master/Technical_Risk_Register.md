# Technical Risk Register — Willpower

| ID | Risk | Likelihood | Impact | Mitigation | Status |
|---|---|---|---|---|---|
| RISK-001 | UE5 not installed on the workspace machine; no editor/packaging execution possible now | Certain (verified) | High — engine-side steps unverifiable until install | All text project files created for real; every editor step written as deterministic procedure with acceptance criteria; `REQUIRES_VERSION_VERIFICATION` tags; press-start acceptance recorded as BLOCKED_WITH_REASON | OPEN |
| RISK-002 | Binary assets (models, anims, audio) cannot be authored here | Certain | Medium — playability depends on proxies | Greybox proxy procedures using engine primitives + full external production specs per asset (Batch_Asset_Manifest) | OPEN |
| RISK-003 | Version drift: authored against UE 5.4.x; installed version may differ | Medium | Medium | Verification protocol in `UE5_Version_Pin.md` step 3–4; no version-fenced APIs in the C++ core | OPEN |
| RISK-004 | C02–C28 minor-beat extraction pending; a later chapter could force earlier-system change | Medium | Medium | Canon spine already locked from `canonauthority.md`; change control §18 (backward-compatible extension, migration steps, regression rerun) | OPEN |
| RISK-005 | Near-attack-on-Grace content (CS_C01_030) is emotionally severe; any accidental player agency there is a canon and ethics defect | Low | High | Beat classified WILL_INACTIVE_CUTSCENE; input hard-locked by sequence gameplay-state track + controller-level input mode; test T-C01-019 asserts zero input passthrough | OPEN |
| RISK-006 | Persistent 57:00 HUD timer could be misread as gameplay fail-timer | Medium | Low | Timer is narrative UI only; no gameplay failure bound to it; turn event fires on story trigger at 44:51 (CCL-0001) | OPEN |
| RISK-007 | Worktree branch contains unrelated project; accidental commits would mix content | Low | Low | Game project and docs live at workspace root, untracked by that branch; no commits made without user request | OPEN |
| RISK-008 | Manuscript edits after anchor generation would silently stale the ledgers | Low | Medium | SHA-1 per anchor; regenerate script on batch open; hash diff flags staleness | MITIGATED |
| RISK-009 | Festival crowd scene (SCN-C01-03) is the Batch 1 performance hotspot (crowd + rides + FX) | Medium | Medium | Crowd budget (≤40 proxy agents, LOD'd, no per-agent tick), instanced booth meshes, Nanite statics; perf test T-C01-PERF-01 | OPEN |
| RISK-010 | Child-character content (Grace, Tommy) requires careful animation/proxy handling to avoid uncanny or exploitative presentation | Medium | Medium | Proxy phase uses stylized capsule-greybox; production spec mandates tasteful framing per cutscene scripts (camera never lingers on gore involving children; Leo is never shown directly — cap and shape language only, exactly as the manuscript stages it) | OPEN |

| RISK-011 | Batch 2: C05 Syndicate cinema block length (~25 min) risks disengagement | Medium | High | Canon-bound; pause-safe playback position checkpoints; skip after first completion; see R-B2-04 | ACCEPTED |
| RISK-012 | Batch 2: Behemoth plating permanence could invalidate earlier-chapter assets if misapplied | Low | High | Save-gated additive state from CE_C06_BEHEMOTH_EXPRESSED; persistence test T-C06-004 | MITIGATED |
| RISK-013 | Batch 2: verbatim cutscene scripts vs in-engine subtitle tables drift | Medium | Medium | Scripts declared source of truth; mechanical extraction + comparison test (R-B2-08) | OPEN |
| RISK-014 | Batch 2: canon invariants distributed across docs (knob order, kill strings, flag order) | Low | High | Each invariant has a named test; mirrored in master ledgers (R-B2-09) | MITIGATED |
