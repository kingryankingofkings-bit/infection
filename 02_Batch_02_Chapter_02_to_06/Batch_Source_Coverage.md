# Batch 2 Source Coverage — Chapters 2–6

Authoritative row set: `Batch_Source_Coverage.csv` (the 112 Batch 2 rows extracted verbatim from `..\00_Master\Story_Beat_Ledger.csv`; regenerate both via `python ..\..\Scripts\Validation\generate_source_anchors.py`).

| Chapter | Manuscript file | Lines | Beats | Gameplay | Hybrid | Cutscene | Status |
|---|---|---|---|---|---|---|---|
| C02 | `03_Chapter_02_The_Doppelganger.md` | 212 | 26 | 3 | 22 | 1 | SPECIFIED |
| C03 | `04_Chapter_03_The_Syndicate_s_Web.md` | 144 | 16 | 0 | 0 | 16 | SPECIFIED |
| C04 | `05_Chapter_04_The_Road.md` | 311 | 30 | 8 | 22 | 0 | SPECIFIED |
| C05 | `06_Chapter_05_Brother_and_Empire.md` | 325 | 24 | 2 | 7 | 15 | SPECIFIED |
| C06 | `07_Chapter_06_Slugs_Bugs_and_the_Plants_They_Love.md` | 217 | 16 | 1 | 14 | 1 | SPECIFIED |
| **Total** | | **1,209** | **112** | **14** | **65** | **33** | |

Coverage law status: every non-blank manuscript line in the five files maps to exactly one story beat (script-validated, zero orphans both directions). Status ceiling is SPECIFIED for all rows — IMPLEMENTED/INTEGRATED/TESTED/CANON_VERIFIED require the engine (see `Batch_Test_Results.md`). Each row carries: source anchors, Will Activity Status, control owner (Will/None only), presentation, scene/segment/cutscene/dialogue IDs, entry/exit dependencies, and test IDs.
