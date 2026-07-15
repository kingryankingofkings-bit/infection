# Batch 1 Canon Audit — Prelude + Chapter 1 (2026-07-11)

Checklist per §17 of the execution mandate, run at batch close:

| # | Check | Result |
|---|---|---|
| 1 | Source-anchor count | 323 in scope (64 PRE + 259 C01); registry hashes recorded |
| 2 | Unmapped anchors in scope | **0** (validator-enforced) |
| 3 | Unmapped major beats | **0** (all 33 majors mapped, ordered, implemented-by-spec) |
| 4 | Unmapped minor beats | **0** (all 17 minors mapped; none merged away — connective beats 0170, 0200, 0220, 0260 etc. retain individual rows) |
| 5 | Skipped pages/paragraphs | **0** — every non-blank line of both files carries a beat |
| 6 | Non-Will playable character | **NONE** — enforced in ledger (control ∈ {Will, None}) and twice in code (controller OnPossess + Grace PossessedBy) |
| 7 | Will-inactive section without cutscene | **NONE** — 20 inactive beats → CS_PRE_010, CS_C01_010, CS_C01_020*, CS_C01_030, CS_C01_040 + scripted hybrid segments (*020 is the hybrid shower entry; classified beat-level in ledger) |
| 8 | Event order | Manuscript order preserved 1:1 (story-order column strictly increasing per anchor order) |
| 9 | Object continuity | Tiger: won→pillow→armed→fall→returned, never absent post-0250 (bDropAllowed=false + T-C01-013); cap/bottle/mobile/table leg staged per ledger |
| 10 | Character knowledge | Will never learns Syndicate involvement in C01 (player-only reveal, CS_C01_040); Grace never told about Mommy/Leo (no added lines — T-C01-012 text audit); Marcus does not know Will exists (SYN_KNOWS_WILL guard) |
| 11 | Injury/mutation state | Bite → Stage1 (numb) → Stage2 (leg) → Immortal onset, matching §3.3.4/§3.3.6; pain never suppressed; no Accelerate (dormant until C09 — invariant coded) |
| 12 | Location/travel | House→festival→house→streets(4 houses)→edge; no teleports; timer values match traversal beats |
| 13 | Inventory/supply | No game-y inventory added; Will carries nothing out but Grace + her tiger (canon-exact) |
| 14 | Chapter entry/exit | PRE and C01 contracts defined; C02 entry state recorded |
| 15 | Cutscene coverage | 5 cutscenes + 8 hybrid scripted segments, all fully scripted with shots/dialogue/events |
| 16 | Gameplay coverage | 12 gameplay + 18 hybrid beats have segments, objectives, micro-steps, tests |
| 17 | Broken references / missing files | None among emitted text files (registration map cross-checked); editor assets are declared-pending, not referenced-as-existing |
| 18 | Invented content check | No invented scenes/bosses/items/locations/powers; all additions are logged ADL-001..010 and canon-neutral |
| 19 | Dialogue integrity | All quoted lines verbatim from manuscript; interior thought delivered as VO with first-person adaptations flagged in scripts (source anchors cited inline) |
| 20 | Packaged-build check | BLOCKED_WITH_REASON: engine absent |

## Verdict
Batch 1 scope is **canon-clean at specification level**. Anchors remain at `SPECIFIED` (not `CANON_VERIFIED`) because implementation/test evidence requires the engine; this is the honest ceiling for this environment and is recorded as the batch's only open gate.
