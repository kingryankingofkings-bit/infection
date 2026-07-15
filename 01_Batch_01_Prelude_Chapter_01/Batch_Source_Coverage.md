# Batch 1 Source Coverage — Prelude + Chapter 1

Data: `Batch_Source_Coverage.csv` (323 rows — one per non-blank source anchor in scope, full no-skip schema, sliced from the master ledger by the generator pipeline).

## Summary
| Chapter | Anchors | Beats | Major | Minor | Gameplay | Hybrid | Cutscene | Status |
|---|---|---|---|---|---|---|---|---|
| PRE | 64 | 14 | 14 | 0 | 0 | 0 | 14 | SPECIFIED |
| C01 | 259 | 36 | 19 | 17 | 12 | 18 | 6 | SPECIFIED |

Two-way reconciliation: every anchor → exactly one beat; every beat → anchor range + outline position + chapter implementation section + cutscene/segment ID + test IDs. Zero orphans in both directions (validator gate in `Scripts\Validation\generate_source_anchors.py` — the batch cannot regenerate its ledgers with a gap).

Status ceiling is `SPECIFIED` (not `CANON_VERIFIED`) solely because engine-side implementation/test evidence is blocked by the absent engine — see `Batch_Test_Results.md`.
