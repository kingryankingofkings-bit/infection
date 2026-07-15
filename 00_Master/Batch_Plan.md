# Batch Plan — Willpower UE5 Adaptation (fixed partition, immutable)

| Batch | Chapters | Chapter Codes | Status |
|---|---|---|---|
| 1 | Prelude + Chapter 1 only | PRE, C01 | **SPECIFICATION COMPLETE (2026-07-11).** All deliverables authored; engine-side execution and press-start acceptance BLOCKED_WITH_REASON (UE5 absent — see `UE5_Version_Pin.md`). Anchors CANON_VERIFIED ceiling: SPECIFIED. |
| 2 | Chapters 2–6 | C02–C06 | **SPECIFICATION COMPLETE (2026-07-14).** 112 beats mapped and specified; chapter implementation docs C02–C06, cutscene scripts (43 sequences), systems doc, §13 deliverables, master ledgers updated; source files extended (combat, Arthur, Grace vitality, save schema v2). Engine-side execution BLOCKED_WITH_REASON (UE5 absent). |
| 3 | Chapters 7–11 | C07–C11 | NOT STARTED — next batch. |
| 4 | Chapters 12–16 | C12–C16 | NOT STARTED |
| 5 | Chapters 17–20 | C17–C20 | NOT STARTED |
| 6 | Chapters 21–24 | C21–C24 | NOT STARTED |
| 7 | Chapters 25–28 + final full-project stacking, wiring, registration, packaging, first-launch-to-credits validation, release audit | C25–C28 | NOT STARTED |

Rules honored: Chapter 2 is not in Batch 1; every chapter appears in exactly one production batch; later batches contain 4–5 chapters; no separate integration-only batch exists (integration lives inside Batch 7).

## Continuation command (deterministic)
To resume at any point, instruct the executing agent:
> "Continue the Willpower UE5 walkthrough per `C:\Users\Kingr\Music\INFECTION\Documentation\00_Master\Batch_Plan.md`. Open the next batch whose status is not COMPLETE. First run `python Scripts\Validation\generate_source_anchors.py` to confirm anchor hashes are unchanged, then extract the batch's chapters into story beats in the same beat-map format inside that script (extending `B`), regenerate the ledgers, and produce the batch deliverables per §13 of the master execution prompt."
