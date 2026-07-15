# Canon Conflict Log — Willpower UE5 Adaptation

Schema per entry: ID | Conflict | Statement A (file/anchor) | Statement B (file/anchor) | Governing source (per Source_Authority_Register) | Selected interpretation | Rejected interpretation | Affected source anchors | Affected implementation IDs | Files requiring revision.

## Entries

### CCL-0001 — Turn-speed rule vs. Will's twelve-minute turn
- **Conflict:** Public canon says bite-to-takeover averages 47 minutes with a 40-minute floor ("The turn came between forty and fifty minutes. Always."), yet Will's turn arrives ~12 minutes after the bite.
- **Statement A:** `02_Chapter_01_New_Bakersfield.md` SRC-C01-P0127, SRC-C01-P0216 (public numbers).
- **Statement B:** same file SRC-C01-P0214–P0218 (timer reads 44:51 ≈ 12 minutes elapsed; "Something in him was burning hotter than the rules allowed").
- **Ruling:** NOT a conflict — the manuscript states the discrepancy deliberately (Will is the anomaly). Both facts are canon and both must appear in-game: the 57:00 HUD timer uses the public rule; the turn event fires at the canonical story moment (timer showing 44:51), not when the timer expires.
- **Affected IDs:** BEAT-C01-0210, BEAT-C01-0320, CS_C01_030, UI_HUD_InfectionTimer.
- **Revisions required:** none; implementation note recorded in Chapter 1 implementation doc.

### CCL-0002 — File-number prefix vs. chapter number
- **Conflict risk:** Manuscript filenames are offset (`02_…` = Chapter 1). Not a canon conflict; a labeling hazard.
- **Ruling:** All IDs use chapter codes (PRE, C01…C28), never file prefixes. Filenames preserved exactly.

No unresolved canon conflicts exist for Batch 1 scope. This log is append-only; later batches add entries here.
