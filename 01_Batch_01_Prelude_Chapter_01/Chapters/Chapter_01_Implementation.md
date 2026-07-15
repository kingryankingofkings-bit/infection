# Chapter 1 Implementation — "New Bakersfield"

## How This Chapter Fits the Overall Game Build
Chapter 1 is the playable vertical slice and the emotional foundation of everything after it: the family the rest of the game grieves, the tiger the rest of the game protects, the bite that starts the mutation stack, and the near-attack that defines Will's core law (he can stop). It introduces and exercises every foundational player-facing system: movement/camera, interaction, scripted conversations, hybrid control-lock sequences, the diegetic infection timer, companion follow/carry, infection input-degradation, checkpoints, and chapter transition. Chapters 2+ reuse all of it; nothing in C01 is throwaway. Entry state: clean post-Prelude. Exit state: the C02 entry contract in `..\..\00_Master\Chapter_Entry_Exit_State_Ledger.md`. Failure symptoms: any beat reachable out of order (anti-sequence-break gates broken), the tiger absent anywhere after 0250, or any input passthrough during CS_C01_030. Success: T-C01-001…020 + perf tests pass in the packaged build.

## Source coverage
36 beats (BEAT-C01-0010…0360) covering SRC-C01-P0001..P0259 in exact manuscript order — 12 gameplay, 18 hybrid, 6 cutscene. Authoritative rows: `..\..\00_Master\Story_Beat_Ledger.csv`; per-anchor rows: `Manuscript_Coverage_Ledger.csv`.

## Chapter state contract
Entry: `WORLD_ACCORDS_SIGNED=true`, chapter pointer C01, Will human/uninjured, Grace/Veronica/Leo alive, morning, `DL_C01_Day` active. Exit: the 17 CE_C01_* flags per the entry/exit ledger; Will `Immortal_Onset` unconscious at the edge; Grace beside him with tiger; autosave `SAVE_C01_END`.

## Scene decomposition (scene table `DT_Scenes_C01`)
| Scene | Beats | Presentation | Entry trigger | Exit condition | Checkpoint |
|---|---|---|---|---|---|
| SCN-C01-01 Dream Cage | 0010 | CS `CS_C01_010` | Chapter map open | Sequence end | — |
| SCN-C01-02 Morning | 0020–0040 | GP `GS_C01_010` | CS end (hard cut to bedroom, control granted lying in bed → rise) | OBJ_C01_010 done (dress/leave bedroom after conversation) | SAVE_C01_MORNING (entry) |
| SCN-C01-03 Festival | 0050–0110 | GP `GS_C01_020` + HY_C01_010/020 | Festival load-in (fade from house door) | All mandatory festival beats consumed (tiger won + vector seen + leave-early conversation) | SAVE_C01_FESTIVAL (entry) |
| SCN-C01-04 Home Evening | 0120–0130 | GP `GS_C01_030` → CS_C01_020 | Walk-home fade | CS_C01_020 end (hall, dark) | SAVE_C01_EVENING (entry) |
| SCN-C01-05 The Turn | 0140–0210 | GP micro + HY_C01_040/050 | Hall control granted | Timer started (CE_C01_TIMER_SET) | — (no saves inside the turn) |
| SCN-C01-06 Finding Grace | 0220–0250 | GP `GS_C01_040` + HY_C01_060/070 | Will stands (post-timer) | House exit with Grace carried + tiger (gate) | SAVE_C01_HOUSE_EXIT (exit) |
| SCN-C01-07 Escape | 0260–0310 | GP `GS_C01_050` + HY_C01_080/090 | Front door out | Edge trigger volume reached | SAVE_C01_STREETS (after HY_C01_090) |
| SCN-C01-08 The Edge | 0320–0350 | CS `CS_C01_030` | Edge trigger | Sequence end | — |
| SCN-C01-09 Mr. Syndicate | 0360 | CS `CS_C01_040` | Auto after CS_C01_030 (map travel to MAP_C01_SyndicateOffice) | Sequence end → C02 handoff | SAVE_C01_END (exit, boundary) |
Every row carries RequiredFlags = the prior scene's ExitFlags (anti-sequence-break; enforced by `UWillChapterFlowSubsystem::EnterScene`).

## Maps and environment
**MAP_C01_NewBakersfield** (persistent) + streamed sublevels `SUB_C01_House`, `SUB_C01_Festival`, `SUB_C01_Streets`, `SUB_C01_Edge`; Data Layers `DL_C01_Day`, `DL_C01_Evening`, `DL_C01_Night_Collapse` (lighting/dressing variants + fire/smoke/siren actors in Night). Construction procedures, dimensions, and dressing lists: `..\Batch_Asset_Manifest.md` (SET-C01-001..005). Key rules:
- **Linear corridor:** blocking volumes + staged vehicles/debris restrict movement to the canonical route (ADL-010). The festival is a loop of six block-facades; the street run is a single 320 m corridor with two vignette alcoves (David's porch; Michael's house — four houses ≈ 60 m from Will's door per SRC-C01-P0164).
- **Story-safe zones:** no procedural scatter inside trigger volumes, cutscene camera frustums, or the vignette alcoves. PCG use in C01 is limited to night debris scatter on the street corridor (graph `PCG_C01_StreetDebris`: seed fixed=1701, slope<25°, density 0.35/m², exclusion via `BP_StorySafeZone` volumes, nav-affecting meshes excluded from spawn set).
- Navigation: NavMesh over house interior + street corridor only (Grace follow). Spawns: PlayerStart tags `PS_C01_Bedroom`, `PS_C01_FestivalGate`, `PS_C01_Hall`, `PS_C01_HouseDoor`, `PS_C01_StreetsCheckpoint` (one per resume point).
**MAP_C01_DreamCage**: 12 m octagon, white-hot rim lights, 20k-crowd audio bed + silhouette cards (sequence-only set). **MAP_C01_SyndicateOffice**: 10 m × 7 m executive office, night city glow + distant fire horizon matte, window wall; Marcus staged silhouette-first (face never memorable — Character_State_Ledger rule).

## Gameplay implementation micro-steps (per playable/hybrid beat)
Numbering per §9.7; representative complete chains below — every beat's trigger/flag/test wiring is in the scene table + beat ledger.

### GS_C01_010 Morning (0020–0040)
1. `SUB_C01_House` day dressing; Grace AI at bedside (animation proxy: idle_shake → step_back).
2. Control granted in bed → prompt IA_Interact "Get up". On use: play get-up montage proxy; DLG_C01_020 scripted conversation runs (line-by-line advance on IA_Interact or auto after VO length; subtitle rows DT_Subtitles_C01 rows 020.01–020.14 — full text in cutscene/dialogue doc).
3. Veronica in bed (proxy, blanket shape + one line), Grace exits shouting (nav move to door + VO).
4. VO internal thought (DLG_C01_025, rows 025.01–025.04 incl. "The infection didn't have a jaw he could break." verbatim) plays over free look; movement restricted to bedroom+hall by closed doors (`CanInteract=false` until conversation ends).
5. OBJ_C01_010 "Get ready — the festival" completes on wardrobe interact → fade → festival.
Failure handling: none (no fail state); reload = scene entry. Tests T-C01-002.

### GS_C01_020 + HY_C01_010/020 Festival (0050–0110)
1. Load-in with family group (Veronica+Grace follow-walk on spline-leashed AI; Leo prop in sling on Will's proxy mesh — sling visible, face shielded).
2. Corridor loop with canon-neutral booth interactions (ADL-009). Mandatory chain enforced by objective sub-steps OBJ_C01_020a–d in order: carousel vignette (interact bench → short scripted camera + DLG_C01_040) → **ring-toss HY_C01_010**: BP_RingTossGame — player aims (IA_Look) + throws (IA_Interact), assist widens capture cone each miss; when 3 rings sunk within a rolling 30 s window (guaranteed by assist ramp), input locks, CS_HY_C01_010 stinger plays (tiger handoff + DLG_C01_050 verbatim exchange incl. "Daddy won him fair."), CE_C01_TIGER_WON set, control returns → tea-party banter conversation (DLG_C01_060) at funnel-cake stand trigger → **vector vignette HY_C01_020**: entering the dart-games trigger locks input 22 s, camera rack-focuses to the gray-windbreaker man's touch–move–touch pattern (3 surfaces), VO DLG_C01_070 ("Danger… drifted." interior lines), CE_C01_VECTOR_SEEN set, control returns; the actor despawns behind a booth (canon: "was gone").
3. Grace bumper-car tug + Veronica sun line (DLG_C01_080) → leave-early conversation → fade home. Tests T-C01-003/004/005.

### GS_C01_030 → CS_C01_020 Evening/Shower (0120–0130)
1. Interaction chain (each a `IWillInteractable` with Gate.Mandatory tag, order-locked by CanInteract chaining): Tylenol to Veronica → Grace pajamas/tiger-side-of-bed (DLG_C01_090) → Leo feed/settle (crib interact; sling stows).
2. Bathroom door interact → CS_C01_020 (shower, boom, screams, water killed — script in Cinematics doc). Sequence end grants control in the dark hall (PS_C01_Hall), `DL_C01_Night_Collapse` activated during the sequence's blackout frame. Tests T-C01-006/007.

### SCN-C01-05 The Turn (0140–0210)
1. Hall gameplay: single lit path (nightlight stars); audio cue chain (wet sound → Grace's wrong cry) via `BP_AudioLedApproach`; only Grace's door is interactable.
2. Door open → **HY_C01_040**: 4 walkable meters inside the room (camera forced-slow walk, no sprint), crossing the reveal line starts `CS_HY_C01_040` (reveal + attack + bite + sirens — input locked; CE flags VERONICA_TURNED, LEO_DEAD, WILL_BITTEN, SIRENS).
3. Sequence hands control back in the hallway mid-crisis (**HY_C01_050**): Veronica crawls (scripted pursuit actor, no free combat); the ONLY interactable is the coffee table (prompt "Tear the leg free"); a proximity failsafe re-prompts if the player circles >25 s (Veronica never reaches Will — her pursuit is leashed; canon has no second bite).
4. Interact → `CS_HY_C01_050`: swing, crack, collapse-sit, refusal-loop VO (DLG_C01_120), wound examination insert, timer set (DLG_C01_125; `StartInfectionTimer(3420)` = 57:00), CE_C01_VERONICA_DEAD + CE_C01_TIMER_SET. HUD timer widget visible from here. Tests T-C01-008/009/010.

### GS_C01_040 Finding Grace (0220–0250)
1. Control returns standing; OBJ_C01_060 "Find Grace"; VO DLG_C01_130.
2. Nursery doorway trigger → HY_C01_060 short lock (doorway vignette + vomit; camera stays at threshold — Leo never shown; cap/mobile/bottle staged); return control.
3. Closet interact → HY_C01_070 scripted scene (full closet dialogue DLG_C01_140 verbatim; flinch beat; embrace; CE_C01_GRACE_FOUND).
4. Wardrobe interact (dress fast montage proxy) → Grace coat interact → door prompt REFUSES exit ("Tiger." — Grace line) until tiger interact (`GiveTiger()` → CE_C01_TIGER_CARRIED) → exit enabled → carry mode auto (SetCarryingGrace true) → SAVE_C01_HOUSE_EXIT. Tests T-C01-011/012/013.

### GS_C01_050 + HY_C01_080/090 Escape (0260–0310)
1. Street corridor, carried-Grace traversal (interact disabled while carrying; sprint allowed); timer visible (54:12 pinned at door-exit event track).
2. David vignette: protected alcove — proximity trigger plays the porch scene actors + DLG_C01_160; Will's "turn her face" is an auto camera+animation response; no interaction, corridor rope keeps distance.
3. Michael's house: door is the only open route object; entering the threshold trigger → HY_C01_080 `CS_HY_C01_080` (reveal, staged by silhouette; backs out scripted; CE_C01_MICHAELS_HOUSE); control returns outside; **Mutation.AdvanceTo(Infected_Stage1)** (input weight begins; VO DLG_C01_175).
4. 40 m later, scripted trip trigger → **HY_C01_090** `CS_HY_C01_090` part A (fall, Grace's elbow, scream, spawn 6 scripted infected + frenzied woman; CE_C01_GRACE_ELBOW) → control returns in CRAWL state (**Mutation.AdvanceTo(Infected_Stage2)**; move-to-Grace micro-input, 6 m, degraded input 0.75) — **fail state:** if the player stalls >20 s, the woman's leap lands early → death screen → reload SAVE_C01_HOUSE_EXIT (canon-safe retry; the canonical kill only plays on success path) → reaching Grace triggers part B (heel kill, tiger returned to her hands via ScriptedTigerTransfer, sweep-up, run; CE_C01_FIRST_KILL_DEFENSE; timer pinned 48:33) → SAVE_C01_STREETS. Tests T-C01-014…017.

### SCN-C01-08/09 (0320–0360)
Edge trigger volume → CS_C01_030 (full script; timer pinned 44:51 by event track then hidden at craving crest; Mutation.AdvanceTo(Immortal_Onset) fired by event track at the wound-seal shot; input fully locked — T-C01-019 asserts zero passthrough including pause) → auto travel to MAP_C01_SyndicateOffice → CS_C01_040 → end card → SAVE_C01_END → C02 handoff (Batch 2 target). Tests T-C01-018/020.

## Objectives (OBJ_C01_010..080)
010 "Get ready — the festival" · 020 "Enjoy the festival with your family" (a–d sub-steps) · 021 "Win Grace the prize" · 022 "Keep an eye on the man in the windbreaker" · 030 "Settle the family in" · 040 "Find out what's wrong" · 050 "Survive" · 060 "Find Grace" · 070 "Leave the house with Grace" · 080 "Get Grace out of New Bakersfield". Linear single-objective display; text table `DT_Objectives_C01`.

## Dialogue
All C01 dialogue IDs (DLG_C01_010…190) use manuscript lines verbatim; interior monologue is VO (never converted to spoken dialogue — mandate §6.5). Full line tables with speaker/timing/subtitle rows live in the two Cinematics docs (script sections double as the dialogue tables; import target `DT_Subtitles_C01`).

## AI (baseline)
Scripted pursuit only: `BP_InfectedScripted` (leashed chase spline, no perception BT — C01 infected are staged threats, not free encounters); Veronica pursuit actor (leashed, never-reaches); Grace follow (`AGraceCompanion` + nav follow at 2.2 m, teleport-catchup >8 m off-screen). Free combat AI intentionally absent until C06 (first canonical open fight) — recorded ruling, not an omission.

## Performance budgets (Windows dev target, 1080p)
Frame ≤16.6 ms (GPU ≤9 ms, game ≤6 ms); festival crowd ≤40 proxies, no per-agent tick (anim sharing); draw calls ≤2,500; streamed sublevel hitch ≤80 ms masked by doorway fades. Test T-C01-PERF-01 (`stat unit`, Insights capture at festival + street fire scene).

## Chapter tests
T-C01-001…020 definitions: `..\Batch_Test_Plan.md`. Canon closure rule: no C01 anchor may pass `TESTED` without its beat's test recorded; `CANON_VERIFIED` additionally requires the audit sign-off in `..\Batch_Canon_Audit.md`.
