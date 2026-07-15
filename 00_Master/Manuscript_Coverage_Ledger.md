# Manuscript Coverage Ledger (companion) — Willpower

Authoritative data: `Manuscript_Coverage_Ledger.csv` (6,608 anchor rows, full no-skip schema) + `Source_Anchor_Registry.csv` (anchor identity + SHA-1 hashes). Both are generated — regenerate via `python Scripts\Validation\generate_source_anchors.py`; never hand-edit.

## Status by chapter
| Scope | Anchors | Status |
|---|---|---|
| PRE | 64 | SPECIFIED (beat-mapped, zero gaps; awaiting IMPLEMENTED/INTEGRATED/TESTED evidence — engine absent, see UE5_Version_Pin.md) |
| C01 | 259 | SPECIFIED (same) |
| C02–C28 | 6,285 | UNMAPPED (anchors immutable + hashed; mapping occurs at each chapter's batch) |

## Status ladder (allowed values)
`UNMAPPED → MAPPED → SPECIFIED → IMPLEMENTED → INTEGRATED → TESTED → CANON_VERIFIED` (+ `BLOCKED_WITH_REASON`).
Promotion rules: SPECIFIED requires beat + presentation + implementation IDs + tests defined (done for Batch 1 scope). IMPLEMENTED requires the engine-side asset/logic to exist. TESTED requires recorded passing runs. CANON_VERIFIED additionally requires the canon audit sign-off against the anchor text. No page/anchor may be closed while any beat inside it is unresolved.
