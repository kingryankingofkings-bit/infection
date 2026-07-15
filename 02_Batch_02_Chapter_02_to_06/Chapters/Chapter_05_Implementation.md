# Chapter 5 Implementation — "Brother and Empire"

## How This Chapter Fits the Overall Game Build
Chapter 5 is the game's antagonist engine room: it explains, in the Syndicate's own voice, why the rest of the game happens. The first fifteen beats are Will-absent scripted cinema (the game's largest cutscene block since the Prelude) delivering: the long-armed Feeder's report (direct payoff of C04's escape), the naming of the Immortal+Weaver combination, the "child breaks the foundation" thesis, the first on-screen Miles — the Accelerate-ruined brother whose cure-hunt is the plot's true motor — the transfusion plan ("his blood into your veins"), Marcus's ALIVE order, Miles's private "I need to activate Immortal first" (the C16/C22 fuse), and the Jonas porch scene — the manuscript's ground-level view of the Accords world, delivered as a deliberate quiet movement between two power scenes. The Will-side back half then runs the road-time-compression system's first full workout (multi-leg travel montage), the flower vignette (the game's tenderness peak before New Ogden), and the dehydration collapse that hands C06 its opening sprint. New builds: MAP_C05_SyndicateTower interior kit (reused C10/C12/C16/C22), Miles's blue corridor + suite set (reused C16), CHR_Miles proxy with wheelchair rig, Jonas settlement porch set (single-scene), road montage legs on MAP_C04_RoadEast extended east (MAP_C05_HighDesert partition), Grace decline state machine (companion vitality cues — reused for every Grace-condition beat through C09). Entry: C04 exit (dry-wash camp). Exit: C06 entry (Will at New Ogden gate, Grace critical, Arthur inbound alone, rifles raised). Failure symptoms: Marcus face resolving in any shot (face-lock persists), Miles standing or walking (he must never leave the chair in C05), Grace's collapse resolvable by player action (no water-management mechanic exists — canon owns the outcome). Success: T-C05-001…012 pass.

## Source coverage
24 beats (BEAT-C05-0010…0240) covering SRC-C05-P0001..P0325 in manuscript order — 2 gameplay, 7 hybrid, 15 cutscene. Will Present = No on beats 0010–0150; control owner `None` on all fifteen. Authoritative rows: `..\..\00_Master\Story_Beat_Ledger.csv`.

## Chapter state contract
Entry: CE_C04_* set; party Will+Grace+Arthur at dry-wash camp; chapter pointer C05. Exit: flags CE_C05_FEEDER_REPORT, CE_C05_STRAINS_CONFIRMED_SYN (Syndicate now knows Immortal+Weaver), CE_C05_WILL_NAMED (SYN_KNOWS_WILL flips **true** here — the Feeder recognized the fighter; this is the ledger-locked moment player knowledge and Syndicate knowledge converge), CE_C05_MILES_REVEALED, CE_C05_TRANSFUSION_PLAN, CE_C05_ALIVE_TODAY_ORDER, CE_C05_MILES_ACTIVATE_LINE, CE_C05_JONAS_WINDOW, CE_C05_FLOWER, CE_C05_LOOK_LIKE_MOMMY, CE_C05_GRACE_COLLAPSE, CE_C05_ARTHUR_RENDEZVOUS_NAMED (shop name given), CE_C05_GATE_REACHED; Grace state `Critical_Dehydration`; Arthur separated (inbound); autosave `SAVE_C05_END` at gate standoff hold.

## Scene decomposition (`DT_Scenes_C05`)
| Scene | Beats | Presentation | Entry trigger | Exit | Checkpoint |
|---|---|---|---|---|---|
| SCN-C05-01 The Tower (Feeder arrival) | 0010 | CS_C05_010 | Chapter open | Sequence end | — |
| SCN-C05-02 The Report | 0020–0060 | CS_C05_020 | Auto | "…before Voss does." dismissal | — |
| SCN-C05-03 Brothers | 0070–0110 | CS_C05_030 | Auto (panel open) | Hand withdraws / "Get out." | — |
| SCN-C05-04 The Order / Alone | 0120 | CS_C05_040 | Auto | "…activate Immortal first." | — |
| SCN-C05-05 Jonas's Porch | 0130–0150 | CS_C05_050 | Auto | "Good luck to anybody those people want that badly." | — |
| SCN-C05-06 The Road to New Ogden | 0160–0190 | GS_C05_010 → CS_C05_060 → HY_C05_010 → CS_C05_070 | Map travel (control returns — dawn leg) | Flower scene ends | SAVE_C05_ROAD |
| SCN-C05-07 Grace Fading | 0200–0230 | GS_C05_020 → HY_C05_020 | Walk leg 2 begins | Arthur's instruction ends | — |
| SCN-C05-08 The Sprint and the Gate | 0240 | HY_C05_030 → CS_C05_080 | "Then he turned… and ran." | Gate standoff hold → C06 | SAVE_C05_END (boundary) |
The five Will-absent scenes play as one master sequence chain (`LS_C05_Master_Syndicate`, shot groups A–E) with no control anywhere inside; pause/skip per profile rules (skip gated on first completion, per CS_PRE_010 policy).

## Maps and environment
**MAP_C05_SyndicateTower** (NEW — persistent interior kit, registered for reuse in C10/C12/C16/C22):
- `SUB_C05_Exterior`: dawn desert approach, outer kill lane, camera masts, secondary door + thumb scanner prop (`BP_SynScanner`, animated). Long-armed Feeder locomotion uses its C04 rig plus the quadruped-stride additive (`AS_LongArm_Lope`).
- `SUB_C05_Office`: polished-concrete desk (tablet, water glass, black file with red clip — hero props), narrow horizontal window ("wound of desert" backdrop matte `MT_C05_DesertSlit`), no guest chair (hierarchy rule: the room contains exactly one chair). Marcus lit per the face-lock law: overhead key catches cheekbones only; every shot over-shoulder, silhouette, hands, or rim.
- `SUB_C05_BlueCorridor` + `SUB_C05_MilesSuite` (NEW): seamless concrete panel door (`BP_MilesPanel`, palm scanner), short blue-painted corridor (carpet, warm filtered light — the tower's only soft materials, by design), suite with window, wheelchair (`SM_Wheelchair_Miles`), blanket cloth sim LOD0-only.
- `SUB_C05_JonasPorch` (NEW, single-scene set): truck-stop porch, dead diesel pumps with painted sign "BLOOD RATION 6 AM / WATER TOKENS 8 AM / NO CREDIT / NO TEETH" (decal `DCL_C05_RationSign` — verbatim text), fence line, water-queue background: two queues split by a chalk strip (crowd proxies ×12, background animation only), mule cart audio.
**MAP_C05_HighDesert** (extension partition east of MAP_C04_RoadEast): three montage legs (pre-dawn / dusk / moonlight Data Layers `DL_C05_Predawn/Dusk/Moon`), culvert + dead-billboard camp micro-sets, flower site (`BP_FlowerPatch` — desert gold instanced cluster, hero flower with pick socket), collapse site, New Ogden approach vista (walls of welded vehicles — matte + 3D gate section `SUB_C05_NewOgdenGate` with parapet guard positions). PCG scrub `PCG_C05_HighDesert`, seed 5001, same exclusion rules as C04.

## Cinematic implementation
Full scripts: `..\Cinematics\Chapter_05_Cutscene_Scripts.md`. Sequences under `/Game/Willpower/Cinematics/Chapter05/`. Possessables: CHR_LongArmFeeder, CHR_Marcus_Proxy (face-lock), CHR_Miles_Proxy (NEW — seated rig, hand-tremor additive `AS_Miles_Tremor`, single 8-frame Accelerate hand-snap for the throat-stop beat), CHR_Jonas_Proxy, CHR_Hank_Proxy, CHR_BleederWoman_Proxy (background), plus Will/Grace/Arthur road cast. The Miles hand-snap is the chapter's one speed image: 8 frames, air-crack audio (AUD-C05-007), then the withdraw — no slow motion (canon: Marcus doesn't flinch; the camera doesn't either).

## Gameplay implementation micro-steps
### GS_C05_010 Road montage legs (0160)
1. Control returns at dawn leg on MAP_C05_HighDesert; party formation from C04 active. Three walkable legs (pre-dawn 250 m, dusk 300 m, moonlight 200 m) joined by time-compression fades (`UWillChapterFlowSubsystem::PlayMontageTransition` — Batch 1 API, first multi-leg use).
2. Leg vignettes: Arthur notebook interact (mandatory, leg 1: "A medical chart or a confession?" DLG_C05_040 rows 01–04); culvert camp trigger (leg 2) → CS_C05_060 banter vignette ("You're both bad at sleeping." — 55 s, locked); scent-shift beat (leg 2 exit): Will walks past firelight — rendered as fade-out on his silhouette (no playable hunt; canon gives no huntable event). Tests T-C05-007/008.
### HY_C05_010 The flower (0180)
1. Leg 3 → day plain: Grace points (VO); soft objective "Let her look". Kneel interact at `BP_FlowerPatch` (mandatory pinch — route blocks until done) → input lock → CS_HY_C05_010 (touch, desert-gold lore, houseplant joke) continuing into CS_C05_070 ("Do I look like Mommy?" / "You look like you. And that's better."). CE_C05_FLOWER + CE_C05_LOOK_LIKE_MOMMY; Grace proxy gains `Prop_Flower` (hair socket — persists through C06; continuity-tracked object OBJ-FLOWER-01). Tests T-C05-009.
### GS_C05_020 Grace fading (0200)
1. Walk leg 4: Grace follow state degrades on a scripted curve (stride falter at 100 m, drag at 200 m, stop-response latency rising — `AGraceCompanion::SetVitality(Declining)`).
2. Canteen interact ×2 (mandatory prompts; the second is "More, Grace." — drinking happens, the decline continues: player action is care, not cure; ADAPTATION_IMPLEMENTATION_DECISION ADL-021: no hydration meter exists — a manageable resource would create a savable-Grace alternate outcome, which is canon-breaking). Arthur closes distance scripted; notebook mark vignette. Test T-C05-010.
### HY_C05_020 The collapse (0210–0230)
1. Carry interact (she lists — catch prompt, auto-success within 1.5 s window or auto-catch: canon catch guaranteed). Carry-walk 80 m with breath-change audio escalation.
2. Breathing-change trigger → input lock → CS_HY_C05_020 three-part scene: "Wake up" (0210) → Arthur's exam + "severe dehydration" (0220) → the instruction + shop name + "The rest of the way." / "Thank you." (0230). CE_C05_GRACE_COLLAPSE + CE_C05_ARTHUR_RENDEZVOUS_NAMED. Arthur detaches from party (companion unregistered — he is scripted-absent until C06 shop scene). Tests T-C05-011.
### HY_C05_030 Sprint for her life (0240)
1. Control returns in Sprint-Carry state: speed 680 (highest yet — virus loving it: FOV push, pain vignette, the self-hate VO), 900 m straight corridor, no stamina, no fail (stalling only stretches time — Grace's state is scripted; T-C05-012 verifies no death state exists here).
2. Gate-approach volume (80 m): forced decel curve to walk (predator-speed suppression — scripted, not player-braked), Grace raised (auto), → CS_C05_080 gate standoff: rifles, "Clinic. She needs water… Please.", Arthur in the heat shimmer, the flower holding. CE_C05_GATE_REACHED → SAVE_C05_END → C06 (hard cut into HY_C06_010's doors-burst). Test T-C05-012.

## Objectives
Will-absent block: none (no control). Will block: OBJ_C05_010 "Keep moving east" · 020 "Let her look" · 030 "Get her to drink" · 040 "Carry her" · 050 "Run". No optional content in this chapter (the road is the content).

## Dialogue
DLG_C05_010…080, manuscript-verbatim: the full Marcus/Feeder interrogation, the complete brothers scene (the game's longest two-hander to date — protected verbatim, no compression), Jonas/Hank porch exchange, notebook/banter/flower/collapse dialogue. Miles's final lines 'I don't need a cure.' / 'I need to activate Immortal first.' are the chapter's button — scripted with the crack-in-glass smile note. Tables: `..\Cinematics\Chapter_05_Cutscene_Scripts.md` → `DT_Subtitles_C05`.

## AI / Audio / VFX
No combat AI. Crowd proxies (Jonas scene, background loops only). AUD-C05-001 tower wind-through-ducts bed, 002 scanner chirp, 003 gagged-scream distant (low-mix, one instance — the tower's cruelty in one sound), 004 blue-corridor room tone (filtered warm), 005 Miles cough set, 006 water-glass set, 007 hand-snap air crack, 008 porch settlement morning bed, 009 montage wind/footstep legs, 010 Grace breath-decline set, 011 gate crowd/rifle set, 012 score: "empire theme" (Marcus), "brothers theme" (cello, frayed), "flower theme" (the C05 tenderness cue — returns in C17). VFX: dust plume on the sprint, heat shimmer material for Arthur's arrival, flower spring-back vertex anim.

## Performance budgets
Cinematic tier for the Syndicate block (single interiors — trivial). Road legs: streaming ≤1.5 GB, PCG ≤8k instances, sprint corridor pre-streamed (no hitch during the 680-speed run — T-C05-PERF-01 validates with Insights trace on the full sprint).

## Chapter tests
T-C05-001…012 + PERF in `..\Batch_Test_Plan.md`. Key invariants: Marcus face-lock audit (every CS_C05_020/030/040 shot), Miles never leaves the chair, SYN_KNOWS_WILL flips true exactly at CS_C05_020's recognition line (flag-timing test), Grace collapse unpreventable, flower prop persists to C06, Arthur absent from party roster between HY_C05_020 and CS_C06_050.
