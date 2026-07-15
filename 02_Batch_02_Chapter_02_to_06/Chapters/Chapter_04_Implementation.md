# Chapter 4 Implementation — "The Road"

## How This Chapter Fits the Overall Game Build
Chapter 4 is the game's survival-loop foundry and its most important relationship build: it converts the one-night horror of C01–C02 into the road life that carries the party to C09, and it introduces Arthur Hawks — the character whose death in C23 the entire endgame stands on. Systems introduced here and reused for the rest of the game: Grace companion-follow (`AGraceCompanion`, introduced as scripted-follow in Batch 1's C01 escape, now promoted to full road-follow with stealth states), hide-inside-object stealth (dumpster — reused for every hold-still beat through C19), free-hand canonical combat against real (non-mindscape) infected via `UWillCombatComponent` in consequence mode, the camp vignette framework (sit points, fire, story interactions — reused C5/C8/C13), forage/hunt interactions, and Arthur companion AI (`AArthurCompanion`: never-ahead, never-inside-arm's-reach follow rules from the manuscript's own blocking). Canon spine advanced: first free-hand kill, sensation-loss onset (palms — the §3.3.6 law starts its clock here), Weaver/Immortal naming, Accords/Roamer lore delivery, the long-armed Feeder's escape (direct cause of C05's report and everything after), and the Arthur watch-pact. Entry: C02 exit contract (Will Immortal_Active, carrying Grace east at night; forearm erased). Exit: C05 entry (dry-wash camp, watch-pact standing, long-armed Feeder loose). Failure symptoms: player able to feed on the squirrel or attack Grace/Arthur (canon break — no such inputs exist), Arthur killable or damageable (NamedTarget invulnerable), long-armed Feeder killable (it must escape — it is C05's messenger). Success: T-C04-001…016 pass.

## Source coverage
30 beats (BEAT-C04-0010…0300) covering SRC-C04-P0001..P0311 in manuscript order — 8 gameplay, 22 hybrid, 0 pure cutscene (Will is present and active for the entire chapter). Authoritative rows: `..\..\00_Master\Story_Beat_Ledger.csv`.

## Chapter state contract
Entry: CE_C02_* all true; Will `Immortal_Active`, ashen skin + dark veining onset materials; Grace carried (tiger held); no supplies, no weapons, night, MAP transition from MAP_C01_NewBakersfield edge. Exit: flags CE_C04_MOMMY_TRUTH, CE_C04_DUMPSTER_SURVIVED, CE_C04_FIRST_FREEHAND_KILL, CE_C04_TOWN_BYPASSED, CE_C04_NEARFEED_CHECKED, CE_C04_FAMILY_DRAWING, CE_C04_SHARK_STORY, CE_C04_TURTLE_MERCY, CE_C04_SENSATION_LOSS_PALMS, CE_C04_ARTHUR_MET, CE_C04_ARTHUR_RECOGNIZED, CE_C04_ACCORDS_LORE, CE_C04_STRAIN_NAMED, CE_C04_FEEDER_ESCAPED, CE_C04_WATCH_PACT; party = Will+Grace+Arthur; inventory: Arthur carries canteen/kukri/radio/bean tin (his — not player inventory); Will's palm sensation flag `Sensation.Palms=Dulled`; autosave `SAVE_C04_END` at camp watch fade.

## Scene decomposition (`DT_Scenes_C04`)
| Scene | Beats | Presentation | Entry trigger | Exit condition | Checkpoint |
|---|---|---|---|---|---|
| SCN-C04-01 Carry East | 0010–0020 | GS_C04_010 → CS_C04_010 | Chapter open (continuous from C02 walk-out) | "No, baby" scene ends | SAVE_C04_ROAD (entry) |
| SCN-C04-02 Gas Station | 0030–0080 | HY_C04_010/020 → GS_C04_020 → HY_C04_030 → GS_C04_030 | Ridge footfall audio volume | Flee sprint escape volume | SAVE_C04_STATION (post-flee) |
| SCN-C04-03 The Basin Overlook | 0080–0100 | CS_C04_020 → GS_C04_040 | Travel-montage end | Forage complete | — |
| SCN-C04-04 Camp One | 0100–0140 | CS_C04_025 → HY_C04_050 → CS_C04_030 | Squirrel catch trigger | Shark story ends (Grace asleep) | SAVE_C04_CAMP1 |
| SCN-C04-05 Night Hunt / Turtle | 0140–0160 | GS_C04_050 → CS_C04_040 | Camp exit (night DL) | Turtle scene ends | — |
| SCN-C04-06 Arthur | 0160–0220 | HY_C04_060 → CS_C04_050/060 | Scent-cue trigger on camp return | Recognition scene ends | SAVE_C04_ARTHUR |
| SCN-C04-07 Accords Lore | 0220–0250 | GS_C04_060 → CS_C04_070 | Sundown travel leg begins | "Maybe both." | — |
| SCN-C04-08 Feeder Attack | 0250–0270 | HY_C04_070 → CS_C04_080 | Ridge spawn trigger | Knuckle-heal scene ends | SAVE_C04_FIGHT |
| SCN-C04-09 The Watch Pact | 0280–0300 | GS_C04_070 → CS_C04_090 | Dry-wash camp trigger | Pact scene ends → C05 | SAVE_C04_END (boundary) |

## Maps and environment
**MAP_C04_RoadEast** (persistent; World Partition, single 4 km east-west corridor — the game's first true traversal map, but still hard-gated: blocking ridge lines and scrub density walls hold the player to the road spine ±60 m, per the linear-game rule):
- `DL_C04_Night` (opening: burning-horizon west skybox `MT_C04_FireHorizon`, moon key light), `DL_C04_Dawn`, `DL_C04_DesertDay` (basin overlook vista with fortified-town matte `MT_C04_BasinTown` — non-enterable by design, bypass route only), `DL_C04_Dusk`, `DL_C04_Night2` (camps).
- Set pieces: `SUB_C04_GasStation` (dead station, leaning pump, **`BP_HideDumpster`** — the reusable hide-object actor: enter/exit interactions, interior camera, lid seam light slit), rock-cluster lore site, dry-wash camps ×2 (`BP_CampSite` reusable actor: fire pit, sit points, bedroll sockets), blackberry wash, turtle wash.
- Procedural staging: PCG scrub/rock scatter `PCG_C04_Scrub` bounded to the corridor, exclusion volumes on road spine, camps, cutscene stages, and the dumpster approach lane (story-safe zones); fixed seed 4001 (deterministic); slope ≤25°; density budget ≤8k instances visible.
- Navigation: navmesh over road spine + fight arenas only; companion nav links at the dumpster and rock cluster.

## Gameplay implementation micro-steps
### GS_C04_010 Carry-walk east (0010)
1. Chapter opens in Carry state (Grace attached, from C02 walk-out — same rig). Movement speed 300; sprint disabled; camera low-fatigue sway.
2. Craving pulses: every 90 s a scent VO+vignette flicker (Grace's elbow) — cosmetic only, no input demanded (the pinning is Will's, not the player's; ADAPTATION_IMPLEMENTATION_DECISION ADL-020: craving is never a player-resisted mechanic in C04, because canon says Will holds it every time — a fail state would create non-canon outcomes).
3. Grace question VO exchanges (DLG_C04_010 rows 01–04) fire on distance intervals. At 400 m: trigger → CS_C04_010 ("Is Mommy coming?"). Tests T-C04-001/002.
### HY_C04_010 Dumpster run (0030)
1. Ridge audio event (wrong-rhythm footfalls, AUD-C04-002) + objective OBJ_C04_020 "Hide". Sprint force-enabled at speed 620 (virus-speed; controller rumble low).
2. 200 m timed run to `BP_HideDumpster`; interact boosts Grace in, second interact climbs in (both mandatory; no timer fail on first attempt — pursuit AI is scripted to arrive 2 s after entry regardless: canon says they made it. Stalling >60 s replays the shriek closer as pressure audio only). Test T-C04-003.
### HY_C04_020 Hold still (0040)
1. Interior state: camera locked to lid seam; input reduced to a single low-intensity "steady breathing" hold (IA_Steady, gating nothing — release does NOT reveal them; it drives Will's audible breath mix only; same ADL-020 rationale).
2. Scripted exterior pass: shadow crosses seam; dumpster slap ×2 (physics impulse + interior camera shake); nail drag (AUD-C04-004, 8 s); craving want-vignette; Grace heartbeat layer. Duration 100 s compressed (manuscript's near-hour rendered by time-skip fade at 70 s, title-less). Exit auto: lid lift into GS_C04_020. Tests T-C04-004.
### GS_C04_020 Crouch stealth (0050–0060 lead-in)
1. Crouch-locked movement around station corner; Grace follow state Stealth (2 m tether, hush idles).
2. Standing infected (`BP_Infected_Roamer` instance, back turned, no perception — scripted discovery): approach volume at 3 m fires the back-up beat; Grace bottle-chime scripted at the 2nd back-step (canon — not player fault; no punishment framing). Hunt cry → HY_C04_030. Test T-C04-005.
### HY_C04_030 First free-hand kill (0060)
1. Combat enabled, single enemy, real damage rules (first consequence-mode fight). Enemy HP tuned to the canonical string: land 3 strikes → scripted finisher CS_HY_C04_030 (jab-jab-cross skull-string + neck twist; 6 s, input locked).
2. On finisher end: CE_C04_FIRST_FREEHAND_KILL; answering screams audio; → GS_C04_030 flee sprint (Grace scoop interact, 300 m corridor, pursuit audio only — no catchable pursuers; canon: they escape). Tests T-C04-006/007.
### GS_C04_040 Camp setup + forage (0090)
1. Overlook → wash: forage interactions (blackberry ×3 nodes → "leave on stone" placement interact — mandatory chain), then hunt trigger. Grace rest state at rock (she stays; leaving radius >80 m pops VO reminder — soft leash only).
2. Squirrel catch is scripted-on-approach (CS_C04_025 near-feed vignette: hand snatches pre-thought, raise-to-lips, "Daddy?" interrupt, jaw-open-one-muscle release). Tests T-C04-008.
### HY_C04_050 The family drawing (0120)
1. Camp vignette: stick interact at fire → CS_HY_C04_050 (hand draws the four figures on its own; snap; gouge burst; "Are you okay?" / "I'm okay, baby."). Splinter heal insert (Immortal grief-ejection image). CE_C04_FAMILY_DRAWING. Test T-C04-009.
2. "Want a story?" interact → CS_C04_030 daddy-shark story (full verbatim script — the game's longest quiet scene; 3:40; no skip on first play per profile rule). CE_C04_SHARK_STORY. Test T-C04-010.
### GS_C04_050 Night hunt + turtle (0140)
1. Two squirrel hunt interactions (catch QTE-free: proximity + IA_Interact; second kill plays over-crush anger beat as animation variant). Turtle discovery: flip interact (mandatory; the mercy is Will's canonical act — one prompt, one outcome). → CS_C04_040 ("It has a crack. See?" / "Everything heals on you now. But it still hurts. Doesn't it?" / "Yes."). CE_C04_TURTLE_MERCY. Tests T-C04-011.
### HY_C04_060 Arthur standoff (0160)
1. Camp-return path: scent cue (gun oil VO + directional vignette) at 40 m → walk-only lock → at 12 m sight of kneeling stranger → input lock → CS_C04_050 (standoff through canteen; 5:10 master scene, four internal shot groups). CE_C04_ARTHUR_MET. Then CS_C04_060 recognition (Usman fight; "I'm not that man anymore."). CE_C04_ARTHUR_RECOGNIZED. Tests T-C04-012/013.
### GS_C04_060 Traveling together (0220)
1. Three-body follow formation active first time: Grace tether to Will 2.5 m; Arthur holds far-side offset 3.5 m, never ahead (`AArthurCompanion` formation rules), blade-side away.
2. Rock-cluster sit trigger → CS_C04_070 Accords lore scene (Feeders/Bleeders/Roamers/Flagstaff; "Maybe both."). CE_C04_ACCORDS_LORE + CE_C04_STRAIN_NAMED. Test T-C04-014.
### HY_C04_070 Three-Feeder attack (0250–0260)
1. Ridge spawn: CS_HY_C04_070 opening insert (kinship rise, Grace-as-shape flash, self-growl, Arthur interposes — 25 s, locked).
2. Combat phase (control returns): Feeder Man A (frenzy rusher — canonical kill string: slip → jab → cross-orbital → double-leg → 3 elbows → scripted 4th), then Feeder Woman (flank AI — scripted haymaker dodge insert (pre-thought dip), then playable: shin-to-knee + choke finisher scripted at 15 s hold). Long-Armed Feeder never enters combat (perch actor; on second kill → calculation insert → escape over ridge — unreachable, collision-off lane). Grace whimper stops pursuit (scripted stop + input lock 3 s). CE_C04_FEEDER_ESCAPED. → CS_C04_080 knuckle-heal + "I can't feel right" palms scene. CE_C04_SENSATION_LOSS_PALMS; `Mutation.Sensation(Palms,Dulled)`. Tests T-C04-015 (fight strings), T-C04-016 (Feeder escape invariant — release-blocking if killable).
### GS_C04_070 Dry-wash camp (0280)
1. Camp Two vignette: bean tin exchange (DLG_C04_150 verbatim banter), radio interact (broken western-routes warning — AUD-C04-009 static bed). Grace sleeps (scripted at vignette end).
2. Fire-watch sit interact → CS_C04_090 watch-pact scene (teacher-patient story; "Because I don't trust me."; terms; "Understand?" / "Yes."). CE_C04_WATCH_PACT → SAVE_C04_END → C05 (C05 opens Will-absent; control does not return — chapter card "CHAPTER 5 — BROTHER AND EMPIRE"). Test T-C04-017.

## Objectives
OBJ_C04_010 "Keep her moving east" · 020 "Hide" · 030 "Stay quiet" · 040 "Get around the town" · 050 "Feed her" · 060 "Come back to her" (night hunt) · 070 "Protect her" (Feeder fight) · 080 "Rest — and watch". Mandatory order; no side objectives.

## Dialogue
DLG_C04_010…160, manuscript-verbatim throughout (Grace's questions, Arthur's every line, the shark story complete); interior monologue VO per §6.5. Full tables: `..\Cinematics\Chapter_04_Cutscene_Scripts.md` → `DT_Subtitles_C04`.

## AI
`BP_Infected_Roamer` (introduced): frenzy rush BT — straight-line charge, no cover logic (canon behavior); hunt-cry alert broadcast. `BP_Feeder_Woman` variant: flank behavior (single scripted flank lane). `BP_Feeder_LongArm`: non-combat perch/flee actor (NamedTarget, invulnerable, scripted exit — appears again visually in C05 CS_C05_010). `AArthurCompanion` (introduced): formation follow, interpose scripted events, invulnerable NamedTarget, never player-commanded (no companion orders UI — he is not a squadmate; he is a character).

## Performance budgets (Windows dev target, 1080p)
Frame ≤16.6 ms; corridor streaming ≤1.5 GB resident; PCG scrub ≤8k instances; max 3 AI active; camp scenes cinematic tier. Test T-C04-PERF-01 (Insights at station flee + Feeder fight).

## Chapter tests
T-C04-001…017 + PERF in `..\Batch_Test_Plan.md`. Key invariants: no input can harm Grace or Arthur (no friendly-fire targets exist), squirrel feed impossible (release checked at CS_C04_025 lock), Long-Armed Feeder always escapes, Arthur's blade never leaves him (prop lock), sensation-loss flag persists into every later chapter's save.
