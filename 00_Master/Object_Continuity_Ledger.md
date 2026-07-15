# Object Continuity Ledger — Willpower
Stable object IDs; every canon-significant object gets a row and (where playable) a persistent world/save record. Batch 1 rows are active; later-batch rows are pre-registered from canon law §3.3.9 to prevent drift.

| Object ID | Object | Introduced | Batch 1 states | Continuity law |
|---|---|---|---|---|
| OBJ_TIGER | Grace's stuffed tiger | BEAT-C01-0080 (won at ring-toss) | Won → on Grace's pillow (bed, evening) → alone on pillow (turn night) → pressed into Grace's arms (0250) → knocked loose at the fall (0300) → returned to her hands (0310) → with Grace at chapter end | **Never lost, never absent, never left behind, Prelude→C28 (§3.3.9).** `bDropAllowed=false` outside the two scripted beats; validation test asserts presence in every scene Grace occupies |
| OBJ_PHONE_TIMER | Will's phone (57:00 timer) | BEAT-C01-0210 | Set at 57:00; canonical reads 54:12 / 48:33 / 44:51; ends with blackout | HUD timer is diegetic; values at beats must equal canon exactly (test T-C01-010) |
| OBJ_TABLE_LEG | Coffee-table leg | BEAT-C01-0190 | Torn loose → swing → rolls from grip | Remains in house; never carried out |
| OBJ_BLUE_CAP | Leo's blue knitted cap (made by Veronica's late mother) | BEAT-C01-0060 (worn) | On Leo at festival → on the limp shape (0150) → stained, on nursery floor (0230) | Grief anchor; shown exactly as manuscript stages it; never an inventory item |
| OBJ_FORMULA_BOTTLE | Formula bottle | BEAT-C01-0200 | On its side, leaking, near nursery door | Set-dressing anchor for CS coverage |
| OBJ_STAR_MOBILE | Nursery star mobile | BEAT-C01-0200/0230 | Turning/creaking above overturned crib | Audio+motion anchor |
| OBJ_SHARK_PAJAMAS | Grace's shark pajamas | BEAT-C01-0030 | Worn all chapter; coat zipped over them (0250) | Costume continuity into C02 |
| OBJ_SLING | Fabric baby sling | BEAT-C01-0060 | Festival only | Not present after festival scenes |
| OBJ_ARTHUR_KUKRI | Arthur's kukri | BEAT-C04-0160 | Belt → drawn (standoff) → sheathed (canteen) → drawn (Feeder fight) → laid bare across knees (watch pact) → with Arthur through C05/C06 | Never leaves Arthur in Batch 2 scope; draw/sheath states are sequence-driven only (prop lock test) |
| OBJ-FLOWER-01 | Desert-gold flower | BEAT-C05-0190 (picked, tucked behind Grace's ear) | Fresh (C05) → shaking-and-holding at the gate (C05 end) → **wilted** against her hair (C06 open) | Material state save-tracked (`ObjectStates`); the C05 closing image and C06 opening image are the same object |
| OBJ-PAJAMAS-01 | Grace's shark pajamas (= OBJ_SHARK_PAJAMAS, Batch 2 state) | — | Worn C02–C04 under coat → **folded away "with unreasonable care"** into her canvas bundle (C05, BEAT-C05-0170) | Stored, not lost; costume switches to road clothes C05+ |
| OBJ-PACK-01/02 | Nikki's canvas packs ×2 | BEAT-C06-0150 | Handed over in the back room; carried into the tunnel | Contents fixed verbatim: water tins, dried food, iodine, thread, hand pump, hunting knife + whetstone, tarp, socks, matches, map, 50 ft climbing rope; present in C07 entry save (test T-C06-012) |
| OBJ_MAP_WALL | Syndicate map wall (`SM_SynMapWall`) | C03 (CS_C03_050) | Red pins ×4 → **gold pin** (C03) → **red cluster around the gold pin** (C06, CS_C06_070) | Persistent prop state `DL_C03_MapState` v1→v2; state must render in every later office scene |
| OBJ_ARTHUR_GEAR | Canteen / notebook (3 pages) / radio / bean tin | C04 | Arthur's possessions, used in camp vignettes; bean tin consumed C04 | His gear, never player inventory; notebook persists (C05 marks) |
| OBJ_IV_SET | Clinic IV (saline) | BEAT-C06-0020 | Placed by nurse → peeled by Will (CS_C06_040) | Single-scene; the careful-peel beat is canon staging |
| — pre-registered (later batches): OBJ_RUTH_SATCHEL (C15, Sutton), OBJ_BLUE_SCARF (C15), OBJ_ARTHUR_SATCHEL (canvas; transitions to Grace after C23), OBJ_CRACKED_PHOTO (human Will), OBJ_BETHANY_SHOTGUN (tungsten-core slug, C27) | | | | Final-gate satchel is **Arthur's** (§3.3.9) |
