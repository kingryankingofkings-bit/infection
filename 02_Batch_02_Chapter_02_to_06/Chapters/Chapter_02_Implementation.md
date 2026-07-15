# Chapter 2 Implementation — "The Doppelganger"

## How This Chapter Fits the Overall Game Build
Chapter 2 establishes the game's inner-war presentation language: the mindscape. Everything the later Doppelganger returns depend on (C23's Immortal strip is delivered by this same antagonist) is built here — the breathing-street environment kit, the mirror-fight combat rules, the temptation-refusal cutscene grammar, and the reflection-vignette motif. It is also the first chapter to use free player combat (mindscape-only, consequence-free by design), softly training melee before C04 makes it canonical. Real-world stakes: the chapter runs in three real seconds; its exit state hands C03/C04 a Will who has accepted that the enemy now lives inside him. Systems: `UWillCombatComponent` (introduced), mindscape map/data-layer kit (introduced), temptation cutscene chain (introduced). Entry state = C01 exit contract. Exit state = C03 entry (world state unchanged except C02 flags — the physical world barely moved). Failure symptoms: any temptation resolvable by player input (canon break), the mirror fight winnable by damage, or the wake scene granting control before CS_C02_120 ends. Success: T-C02-001…014 pass.

## Source coverage
26 beats (BEAT-C02-0010…0260) covering SRC-C02-P0001..P0212 in manuscript order — 3 gameplay, 22 hybrid, 1 cutscene. Authoritative rows: `..\..\00_Master\Story_Beat_Ledger.csv`.

## Chapter state contract
Entry: all 17 CE_C01_* flags true; Will Immortal_Onset, unconscious mid-lunge over Grace; Grace pinned, screaming; night, town edge. Exit: CE_C02_* flags (DOPPEL_MET, RELIEF_REFUSED, GRIEF_REFUSED, POWER_REFUSED, ABANDON_REFUSED, DOPPEL_STANDING_THREAT, WAKE_3SEC, GRACE_EMBRACE, BITE_ERASED, REFLECTION_SEEN); Will `Immortal_Active`, walking east carrying Grace; Grace has tiger; forearm wound erased; autosave `SAVE_C02_END`.

## Scene decomposition (scene table `DT_Scenes_C02`)
| Scene | Beats | Presentation | Entry trigger | Exit condition | Checkpoint |
|---|---|---|---|---|---|
| SCN-C02-01 Breathing Street | 0010–0050 | GP `GS_C02_010` + HY_C02_010 | Chapter open (hard cut from CS_C01_040 end card) | CS_C02_020 end (street vanishes) | SAVE_C02_MINDSCAPE (entry; mindscape-safe slot) |
| SCN-C02-02 White Room | 0060–0080 | HY_C02_020 → CS_C02_030 | Auto (DL swap) | "No." refusal fires | — |
| SCN-C02-03 Return/Guilt | 0090 | CS_C02_040 | Auto | Sequence end | — |
| SCN-C02-04 Grief Trap | 0100–0120 | HY_C02_030 → CS_C02_050 | DL_C02_Bedroom activates | Bedroom dissolve | — |
| SCN-C02-05 Horde & Arena | 0130–0160 | HY_C02_040 → CS_C02_060/070 | Street DL return | Arena collapse | — |
| SCN-C02-06 The Truth | 0170–0200 | CS_C02_080/090/100 | DL_C02_Highway activates | Road collapse | — |
| SCN-C02-07 Shatter | 0210–0220 | CS_C02_110 | Street (dying) DL | "DADDY!" shatter | — |
| SCN-C02-08 Wake | 0230–0260 | CS_C02_120 + HY_C02_050/060 | Map travel to MAP_C01_NewBakersfield edge | Walk-out trigger → C03 | SAVE_C02_END (exit, boundary) |
No mid-mindscape checkpoints: the dream is one uninterruptible canonical unit; death/reload inside it returns to SAVE_C02_MINDSCAPE (dream restart is fiction-safe — "every night").

## Maps and environment
**MAP_C02_Mindscape** (persistent) with Data Layers as dream "rooms": `DL_C02_Street` (breathing New Bakersfield: pulsing wall material `M_Mindscape_Breathing` with WorldPositionOffset sine, purple-bleed streetlights bent via spline meshes, skin-pavement material with subsurface + footstep yield decals), `DL_C02_WhiteRoom` (unbounded white: exponential fog density 0.9, single unbounded floor plane, no sky), `DL_C02_Bedroom` (re-dressed copy of SUB_C01_House interior — REUSES Batch 1 house set with warm lamplight variant; crib upright, mobile still), `DL_C02_Arena` (REUSES MAP_C01_DreamCage set, expanded 2× via cage-wall scale event), `DL_C02_Highway` (2-lane cracked highway corridor, 180 m, morning-clean lighting — deliberately the only clean daylight in the chapter). Story-safe rule: zero procedural scatter in all mindscape layers (hand-dressed; the dream must not vary between playthroughs — seed-free determinism). Wake scene reuses **MAP_C01_NewBakersfield** `SUB_C01_Edge` + `DL_C01_Night_Collapse` (no new build).

## Gameplay implementation micro-steps
### GS_C02_010 Mindscape arrival (0010–0020)
1. Chapter open: spawn PS_C02_Street; input mode Gameplay; movement only (interact limited to two inspect points).
2. Walk corridor 40 m (blocking volumes; streets loop visually via matte). Footstep yield: material parameter pulse + `AUD_C02_SkinStep` per step.
3. Inspect point "hands" (`IWillInteractable`, mandatory): camera closeup insert of unscarred hands + VO DLG_C02_010 rows 01–03 ("They were never real." is the doppelganger's line — plays as 0030 trigger, not here).
4. Crossing the center-street trigger fires CS_C02_010. Tests T-C02-001/002.
### HY_C02_010 Mirror fight (0040)
1. `UWillCombatComponent::SetCombatEnabled(true)`; enemy `BP_Doppelganger` (tag NamedTarget; HP floors at 1 — unkillable by design).
2. Doppelganger AI mirrors: it queues the player's last-used strike and answers with the canonical counter (data table `DT_C02_MirrorRules`: Jab→slip-outside, Cross→mirror-cross, Hook→eat-and-lean-in). Every wound it takes plays `M_DoppelHeal` seal FX within 0.8 s (canon: heals faster than hurt).
3. After 45 s OR 12 landed strikes (whichever first), scripted beats interleave (CS_HY_C02_010 stingers: brow split/heal at strike 4; the laugh at strike 8).
4. Player knee input (IA_AltAttack) at any point ≥45 s → catch trigger → CS_C02_020 (clinch, "Relief.", street vanish). If never thrown, auto-catch at 90 s (canon outcome guaranteed). Tests T-C02-003.
### HY_C02_020 White room (0060)
1. DL swap under 1 s white flash; movement allowed, no combat; one mandatory inspect ("your hands" — human again, scars restored closeup).
2. Inspect → input lock → CS_C02_030 (temptation + "Grace." + refusal 0070–0080). Tests T-C02-004.
### HY_C02_030 Grief-trap house walk (0100)
1. DL_C02_Bedroom active; forced walk (no sprint), route: hall → nursery doorway (camera pulls to sleeping Leo; interaction refused — "his hand won't cross the threshold") → Grace's room doorway → bedroom trigger.
2. Bedroom trigger → CS_C02_050 (0110–0120 full script). No alternate routes; doors close behind (one-way). Tests T-C02-006.
### HY_C02_040 Horde wave (0130)
1. Street DL returns (dressing state "dying"); combat enabled; `BP_MindscapeHorde` spawner: waves of 3, unnamed targets (free kills allowed — the only free-kill combat in Batch 2, safe because these are dream bodies).
2. At 8 kills OR 60 s: two grapplers script-attach → storefront crash sequence CS_HY_C02_040 → arena DL. Fail state: HP zero in the wave → dream-death vignette (white flash) → wave restarts (fiction-safe). Tests T-C02-007.
### HY_C02_050 Apology crawl (0240)
1. Post-CS_C02_120 control returns in CRAWL state (reuses C01 crawl rig), 4 m toward Grace; input weight 0.4; VO apologies (DLG_C02_090) advance per meter.
2. Reaching her → CS_HY_C02_050 (embrace + eye-reading, scripted; CE_C02_GRACE_EMBRACE). No fail state (she is not a timer). Tests T-C02-012.
### HY_C02_060 Walk out (0260)
1. Control returns standing, Grace carried; walk east 60 m corridor past the darkened car.
2. Car trigger (mandatory route pinch) → CS_HY_C02_060 reflection vignette (2.5 s lock) → control back → edge trigger → SAVE_C02_END → C03. Tests T-C02-014.

## Objectives
OBJ_C02_010 "Face the thing wearing your face" · OBJ_C02_020 "Refuse it" (white room/grief) · OBJ_C02_030 "Keep refusing" (arena/highway/shatter) · OBJ_C02_040 "Get back to Grace" · OBJ_C02_050 "Keep moving east". Objective UI suppressed inside cutscenes; mindscape objectives render in the dream's typeface variant (UI spec, Systems doc).

## Dialogue
DLG_C02_010…100, all manuscript-verbatim (doppelganger's lines, Veronica's false-bedroom lines, Grace's wake lines); interior monologue stays VO. Full line tables in `..\Cinematics\Chapter_02_Cutscene_Scripts.md` → `DT_Subtitles_C02`.

## AI
`BP_Doppelganger`: mirror-rule combat AI (data-driven, no BT — deterministic counters). `BP_MindscapeHorde`: leashed swarm, 3 active max, no perception (spawn-directed). Both mindscape-only; neither persists past C02 (the C23 return will re-instance).

## Performance budgets (Windows dev target, 1080p)
Frame ≤16.6 ms; mindscape breathing materials ≤2 ms GPU total (single master material, instanced); white room is the cheap scene (recovery headroom); horde ≤10 active proxies. Test T-C02-PERF-01 (Insights at street + horde wave).

## Chapter tests
T-C02-001…014 in `..\Batch_Test_Plan.md`. Canon closure per master rules. Key invariants: doppelganger unkillable (damage floor), all four refusals cutscene-resolved (no input path to acceptance), wake scene input-locked until CS_C02_120 end, tiger present in every Grace shot.
