# Chapter Entry/Exit State Ledger — Willpower
Contract format: flags = canon-event flags in `UWillCanonStateSubsystem`; all values persist via `UWillSaveGame`.

## PRELUDE
- **Entry (New Game):** clean profile; no flags; no inventory; chapter = PRE.
- **Exit:** WORLD_ACCORDS_SIGNED=true → auto-transition to C01. No player state exists yet (no control occurred).

## CHAPTER 1 — New Bakersfield
- **Entry:** WORLD_ACCORDS_SIGNED=true. Will: human, uninjured, unarmed, civilian clothes. Grace alive (age 6). Veronica alive. Leo alive. Location: Power house bedroom, morning. Timer inactive. Mutation state: none.
- **Exit (→ C02 entry contract):**
  - Flags true: CE_C01_TIGER_WON, CE_C01_VECTOR_SEEN, CE_C01_VERONICA_TURNED, CE_C01_LEO_DEAD, CE_C01_WILL_BITTEN, CE_C01_SIRENS, CE_C01_VERONICA_DEAD, CE_C01_TIMER_SET, CE_C01_GRACE_FOUND, CE_C01_TIGER_CARRIED, CE_C01_MICHAELS_HOUSE, CE_C01_GRACE_ELBOW, CE_C01_FIRST_KILL_DEFENSE, CE_C01_EDGE_REACHED, CE_C01_NEAR_ATTACK, CE_C01_IMMORTAL_ONSET, CE_C01_SYNDICATE_REVEAL.
  - Will: unconscious at the town edge; left forearm bite **sealed** (Immortal onset); infection established; wearing jeans/shirt/boots.
  - Grace: alive, beside Will, scraped elbow (CE_C01_GRACE_ELBOW), coat over shark pajamas, **tiger in hand (permanent)**.
  - Veronica: dead (house). Leo: dead (nursery). New Bakersfield: burning/fallen.
  - Player knowledge (not Will's): Syndicate caused the fall; Syndicate does not know Will's identity (§3.3.10 guard flag SYN_KNOWS_WILL=false).
  - HUD timer removed. Chapter pointer = C02. Autosave `SAVE_C01_END` written during CS_C01_040's outro fade.

## CHAPTER 2 — The Doppelganger
- **Entry:** = C01 exit. Will unconscious mid-lunge over Grace (the mindscape runs in three real seconds); mutation Immortal_Onset.
- **Exit (→ C03):** flags CE_C02_DOPPEL_MET, RELIEF_REFUSED, GRIEF_REFUSED, POWER_REFUSED, ABANDON_REFUSED, DOPPEL_STANDING_THREAT, WAKE_3SEC, GRACE_EMBRACE, BITE_ERASED, REFLECTION_SEEN. Will `Immortal_Active`, walking east carrying Grace; forearm wound erased; Grace has tiger; world state otherwise = C01 exit. Autosave `SAVE_C02_END`.

## CHAPTER 3 — The Syndicate's Web (Will-absent)
- **Entry:** = C02 exit; Will's physical state passes through untouched (he walks east during all of it).
- **Exit (→ C04):** player-knowledge flags CE_C03_VECTOR_CONFIRMED, MILES_NAMED, STOPPED_HIMSELF_REPORT, FIND_HIM_ORDER, TAO_SEEDED, GOLD_PIN, ALIVE_ORDER. **SYN_KNOWS_WILL stays false** (a report, not a name). Map wall: gold pin placed (persistent `DL_C03_MapState`). Autosave `SAVE_C03_END`.

## CHAPTER 4 — The Road
- **Entry:** = C03 exit; C04 resumes Will mid-walk, night, MAP_C04_RoadEast; party Will+Grace; no supplies.
- **Exit (→ C05):** flags CE_C04_MOMMY_TRUTH, DUMPSTER_SURVIVED, FIRST_FREEHAND_KILL, TOWN_BYPASSED, NEARFEED_CHECKED, FAMILY_DRAWING, SHARK_STORY, TURTLE_MERCY, SENSATION_LOSS_PALMS, ARTHUR_MET, ARTHUR_RECOGNIZED, ACCORDS_LORE, STRAIN_NAMED, FEEDER_ESCAPED, WATCH_PACT. Party Will+Grace+Arthur at dry-wash camp; mutation `Sensation_Loss_1` (palms — §3.3.6 clock started); Arthur carries canteen/kukri/radio/tin (his gear, not player inventory); long-armed Feeder loose (→ C05 report). Autosave `SAVE_C04_END`.

## CHAPTER 5 — Brother and Empire
- **Entry:** = C04 exit; opens Will-absent (Syndicate tower block).
- **Exit (→ C06):** flags CE_C05_FEEDER_REPORT, STRAINS_CONFIRMED_SYN, **WILL_NAMED (SYN_KNOWS_WILL flips true here)**, MILES_REVEALED, TRANSFUSION_PLAN, ALIVE_TODAY_ORDER, MILES_ACTIVATE_LINE, JONAS_WINDOW, FLOWER, LOOK_LIKE_MOMMY, GRACE_COLLAPSE, ARTHUR_RENDEZVOUS_NAMED, GATE_REACHED. Will at New Ogden gate carrying Grace (`Critical` dehydration, flower behind ear OBJ-FLOWER-01); Arthur detached, inbound alone; rifles raised. Autosave `SAVE_C05_END`.

## CHAPTER 6 — Slugs, Bugs, and the Plants They Love
- **Entry:** = C05 exit (hard cut into the hospital doors; no control frame between).
- **Exit (→ C07):** flags CE_C06_NURSE_ALARM, IV_PLACED, BLAKE_MET, CAPTURE_ORDER, BEHEMOTH_EXPRESSED, BRUTE_NAMED, BEHEMOTHS_DOWN, WEAVER_KILLED, IM_DADDY, SHOP_REACHED, BLAKE_IDENTIFIED, PACKS_ACQUIRED, TUNNEL_ENTERED, BLAKE_REPORT, RED_CLUSTER. Will mutation `Behemoth_Expressed` (permanent plating); Grace `Recovering`; party Will+Grace+Arthur inside the sealed smuggler tunnel (left-wall rule live, Arthur's light on); inventory PACK-01/02 (contents per manuscript list); flower wilted; Nikki stays above; map wall red cluster around the gold pin; Blake alive, reporting to Marcus; "next phase" his. Autosave `SAVE_C06_END`.

## CHAPTERS 7–28
Contracts authored at each chapter's batch opening from the full-text extraction; canonical spine constraints already binding (examples): C09 exit = family separated (Will→Reno Command, Grace+Arthur→Paris); C23 exit = Arthur dead, satchel = Arthur's, Immortal stripped; C28 exit = Grace inside / Will outside, credits state. This ledger is extended per batch; no chapter transition may ship undefined (batch gate 12).
