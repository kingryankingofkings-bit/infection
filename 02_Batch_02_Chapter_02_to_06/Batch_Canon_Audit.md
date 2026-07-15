# Batch 2 Canon Audit — Chapters 2–6

Run per §17 at batch close. Source of truth: manuscript files `03_…` through `07_…`, `canonauthority.md`, character canon files, Batch 1 ledgers.

1. **Source-anchor count:** 1,209 C02–C06 lines anchored; 0 unmapped (script-validated).
2. **Unmapped beats:** 0 major, 0 minor.
3. **Skipped pages/paragraphs:** none — line-range union per chapter is contiguous 1..N (validated).
4. **Non-Will playable-character check:** PASS. No sequence grants control of any other character; `AArthurCompanion::PossessedBy` and `AGraceCompanion` enforce refusal in code; C03 and C05's Will-absent blocks are 100% cutscene.
5. **Will-inactive-without-cutscene:** PASS (31 inactive beats → CS_C03_010–050, CS_C05_010–050, CS_C06_070 + C02 wake framing; all scripted in full).
6. **Event order:** PASS — story-order column strictly increasing 510→1580 across the batch; no beat reordered against the manuscript.
7. **Object continuity:** tiger (never detaches except scripted beats — C02 wake verified present), OBJ-FLOWER-01 (picked C05, wilted C06, tracked), OBJ-PAJAMAS-01 (worn C02–C04 → folded away C05 — ledger updated), OBJ-ARTHUR-KUKRI (never leaves him), OBJ-PACK-01/02 (created C06, carried into C07), map wall (gold pin C03 → red cluster C06, persistent). No breaks.
8. **Character knowledge:** Syndicate: anomaly-class only through C04; name at C05 recognition (SYN_KNOWS_WILL flip frame-locked); Blake knows location at C06. Will: never learns C03/C05 Syndicate content (no leak into his dialogue — audited). Mira: unconvinced, no proof. Arthur: learns strain picture C04, Behemoth C06, Blake identity C06. Grace: never told about Leo/Veronica beyond C04's "No, baby." PASS.
9. **Injury/mutation state:** Immortal onset C01 → active C02 (bite erased) → Weaver named C04 → sensation loss palms C04 (§3.3.6 clock started) → Brute+Behemoth expressed C06. Mutation_State_Ledger updated; no early access (Heavy strike code-gated). PASS.
10. **Location/travel:** New Bakersfield edge → east road → basin bypass → high desert → New Ogden → tunnel. Continuous; no teleports. Syndicate tower and Jonas settlement are Will-absent parallel locations. PASS.
11. **Inventory/supply:** Will party has nothing until C06 packs (verified: no pickup interactions grant items in C02–C05 beyond Arthur's own gear, which stays his). PASS.
12. **Chapter entry/exit:** contracts authored for all five chapters (`..\00_Master\Chapter_Entry_Exit_State_Ledger.md` extended); each exit = next entry. PASS.
13. **Cutscene coverage:** 32 cutscene + 66 hybrid beats → 43 scripted sequences across five Cinematics docs; every CS_/HY_ ID in the ledger has a script. PASS.
14. **Gameplay coverage:** 14 gameplay beats → GS segments with micro-steps in the five implementation docs. PASS.
15. **Broken references:** doc-level link audit run (all relative paths in Batch 2 docs resolve). PASS.
16. **Missing files:** none against the §13 required list.
17. **Missing asset specs:** none — Batch_Asset_Manifest covers all referenced new assets, with EXT (external production) rows honestly flagged.
18. **Test coverage:** every beat row carries ≥1 test ID; every test authored in the plan.
19. **Packaged-build check:** BLOCKED_WITH_REASON (UE5 absent).

## Adaptation decisions recorded this batch (`..\00_Master\Adaptation_Decision_Log.md` — ADL-020…023)
- **ADL-020** Craving is never a player-resisted mechanic in C04 (canon: Will holds it every time; a fail state would create non-canon outcomes).
- **ADL-021** No hydration meter in C05 (a manageable resource would create a savable-Grace alternate outcome).
- **ADL-022** The grief trap shows Leo clearly because it is the lie; the truth stays unshown (consistent with C01 framing laws).
- **ADL-023** Doctrine-frame narration: Marcus interior lines rendered as V.O./text-card only inside the C03/C06 doctrine montage frames; nowhere else.

## Conflicts
None found requiring the Canon_Conflict_Log this batch (no contradictions between manuscript and canon-support files surfaced in C02–C06 extraction).
