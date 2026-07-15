# Batch 2 Component Instructions — Systems introduced or extended in Chapters 2–6

Format per master execution prompt §10. Batch 1 components (`..\..\01_Batch_01_Prelude_Chapter_01\Systems\Component_Instructions_Core.md`) are extended, never replaced; every extension here lists its change-control record per §18.

---
## [SYS-B2-01] — `UWillCombatComponent` (NEW)
### How This Component Fits the Overall Game Build
Will's bare-hand melee is the only combat system the game ever has (Will never uses weapons in Batch 2 scope). Introduced consequence-free in the C02 mindscape so the player learns the rhythm before C04 makes kills canonical; carries every fight through C28. Called by `AWillPlayerController` input handlers (IA_Attack→Jab/Cross chain, IA_AltAttack→Heavy/knee, IA_Dodge); calls enemy damage interfaces, `UWillCutsceneSubsystem` (finisher handoff), `UWillMutationComponent` (strike gating). Owns strike tuning data; reads mutation state. Upstream: input architecture, WillCharacter (Batch 1). Downstream: every encounter from C02 on; the C06 boss framework. First chapter: C02. Extended: C06 (Heavy strikes on Behemoth expression). Initialized with the character; no save state of its own (enable flags come from scene rows). Failure at play: strikes not landing (trace layer), finishers never firing (soft-lock at HP floor), or a protected actor taking damage (canon break). Validated by T-C02-003/007, T-C04-006/015, T-C06-005…008 plus unit-style checks in `Tests\`.
### Requirement / Source & Canon Link
BEAT-C02-0040 (mirror fight), C02-0130 (horde), C04-0060/0260, C06-0070…0090. Canon constraints (finisher-only kills of named targets, protected allies, mutation gating) are compiled into the component — see header comments in the file.
### Technical Ownership / Files
Module `Willpower`, runtime. Files (created last session, complete): `Willpower\Source\Willpower\Combat\WillCombatComponent.h` / `.cpp` (NEW). BP wrapper `BP_WillCharacter` gains the component instance (editor step below).
### Data Contract
`EWillStrike {Jab, Cross, Heavy}`; damages 12/24/48 pre-multiplier; `StrikeReach` 180 cm; delegates `OnFinisherRequested(AActor*)`, `OnCombatTargetKilled(AActor*)`; `bCombatEnabled` scene-row driven, default false. Protected exclusion via gameplay tag `Willpower.Combat.Protected` at trace layer. No replication (single-player). Persistence: none.
### Construction Procedure (engine-side, `REQUIRES_VERSION_VERIFICATION` on menu names, pinned 5.4.x)
1. Compile module (component already in source; verify `Willpower.Build.cs` — no new deps needed). Expect clean compile; on failure check include path `Core/WillTypes.h`.
2. Open `BP_WillCharacter` → Add Component → Will Combat Component. Defaults as compiled.
3. Register tags: `Willpower.Combat.Protected`, `Willpower.Combat.NamedTarget` in `Config\DefaultGameplayTags.ini` (MODIFIED file — rows added).
4. Bind inputs in `AWillPlayerController` (already wired in source: verify `IA_Attack`, `IA_AltAttack`, `IA_Dodge` assets exist under `/Game/Willpower/Input/` and rows exist in `IMC_Gameplay`).
5. Tag `BP_GraceCompanion`, `BP_ArthurCompanion` with `Willpower.Combat.Protected`; tag Doppelganger/Blake/LongArm with `Willpower.Combat.NamedTarget`.
6. Verify: PIE in the C02 street scene — strikes land on `BP_Doppelganger`, damage floors at 1 HP, `OnFinisherRequested` logs. Failure response: check target tag spelling first (it is the common defect).
### Wiring / Runtime Flow / Tests / Completion Gate
Input → RequestStrike → montage window + sphere trace → damage or finisher broadcast → cutscene subsystem plays CS_HY_* → control return. Tests T-SYS-B2-01a (protected actor untouchable), 01b (named target floor), 01c (Heavy rejected pre-C06 state). Gate: all three pass in PIE + C02/C04/C06 chapter tests green.

## [SYS-B2-02] — `AArthurCompanion` (NEW)
### How This Component Fits the Overall Game Build
Arthur is the party's second permanent member (C04→C23) and the manuscript's blade-discipline embodied: never playable, never possessable (PossessedBy override ejects non-AI controllers), never ahead of Will, never inside arm's reach, blade-side clear. Called by scene rows (stance changes, detach/rejoin); calls nav follow. First chapter C04; extended C05 (Detached), C06 (rejoin). Save relevance: party roster + stance in chapter snapshots. Failure at play: Arthur pathing ahead of Will (formation defect), taking damage, or being targetable. Files: `Willpower\Source\Willpower\Character\ArthurCompanion.h` / `.cpp` (NEW, complete). Stances: `GuardedFollow` / `BetweenWillAndGrace` / `Detached`. Construction mirrors `AGraceCompanion` (Batch 1 §SYS-07): BP child `BP_ArthurCompanion`, kukri child StaticMesh socketed `hip_r` with sequence-only draw states, AI controller `AIC_Companion` reuse. Tests T-SYS-B2-02a (possession refusal), 02b (formation invariants over 500 m autopath), 02c (detach/rejoin roster integrity). Gate: C04–C06 chapter tests green.

## [SYS-B2-03] — `AGraceCompanion` vitality extension (MODIFIED — change control §18)
Original: Batch 1 follow/scripted states. Extension: `SetVitality(Normal|Tired|Declining|Critical|Recovering)` driving stride falter, stop-latency, carry weight cues (C05 decline arc, C06 recovery). Backward compatible: default Normal preserves all Batch 1 behavior; C01 regression tests rerun (T-C01-005/011 unaffected — recorded in Batch_Test_Results). Affected chapters: C05+ (declared for C08/C09 reuse). Files: `GraceCompanion.h/.cpp` MODIFIED. Save: vitality enum added to save schema v2 (migration: absent field → Normal). Tests T-SYS-B2-03a (curve determinism), 03b (save round-trip).

## [SYS-B2-04] — Mindscape environment kit (NEW, content)
Breathing-street master material `M_Mindscape_Breathing` (WPO sine, amplitude parameter), skin-pavement `M_Mindscape_SkinPavement` (subsurface + footstep yield decal spawner), white room (`DL_C02_WhiteRoom` fog/floor recipe), dissolve FX `NS_C02_GriefDissolve`, arena morph set. Zero-scatter law (hand-dressed only). Owner: MAP_C02_Mindscape; reused C23. Specs + budgets in Batch_Asset_Manifest rows AST-C02-*. Gate: T-C02-PERF-01 ≤2 ms GPU for breathing set.

## [SYS-B2-05] — Hide-object stealth (`BP_HideDumpster`) (NEW)
Enter/exit interactions, interior seam camera, exterior scripted-pass hooks, `IA_Steady` breath-hold cosmetic input. First: C04 dumpster; reused every hold-still beat through C19. No detection model exists (canon scenes are scripted) — the actor is a staging container, honestly documented as such. Tests T-C04-003/004.

## [SYS-B2-06] — Camp vignette framework (`BP_CampSite`) (NEW)
Fire pit + sit points + bedroll sockets + vignette interaction slots (story, drawing, radio, watch). Drives DLG/CS chains from data (`DT_CampVignettes_C04/05`). First: C04 Camp One; reused C05 legs, C08, C13. Tests T-C04-008/009/017.

## [SYS-B2-07] — Enemy classes (NEW): `BP_Infected_Roamer`, `BP_Feeder_Woman`, `BP_Feeder_LongArm`, `BP_Feeder_Behemoth`, `BP_Feeder_Weaver`, `BP_Doppelganger`, `BP_MindscapeHorde`
Per-class BT/behavior notes live in the chapter implementation docs; shared skeleton strategy in Batch_Asset_Manifest. Canon locks compiled in: LongArm invulnerable+escaping (C04/C05), Doppelganger damage floor (C02), Behemoth cot-turn scripted event (C06), Weaver Grace-seek reaching only scripted catch points (C06). Gate: invariant tests T-C04-016, T-C02-003, T-C06-005/008.

## [SYS-B2-08] — Boss-encounter framework (`BP_Encounter_C06_Hospital`) (NEW)
Phased scripted-combat container: phase table (enemies, stinger preconditions, scripted-event hooks, camera inserts), completion contract → cutscene handoff. Template for every authored fight through C28. Registered in Master_System_Dependency_Graph. Tests T-C06-005…008 + framework unit T-SYS-B2-08a (phase-order determinism).

## [SYS-B2-09] — Road/travel systems (EXTENDED): time-compression montage legs (`UWillChapterFlowSubsystem::PlayMontageTransition` — Batch 1 API, first multi-leg use), MAP_C04_RoadEast / MAP_C05_HighDesert World Partition corridors, PCG scrub graphs `PCG_C04_Scrub`/`PCG_C05_HighDesert` (fixed seeds 4001/5001, corridor bounds, story-safe exclusions per §7.10 — full parameter tables in the chapter implementation docs). Change control: no Batch 1 API modified; new call sites only.

## [SYS-B2-10] — Input additions (MODIFIED: `Config\DefaultInput.ini`, IMC_Gameplay)
NEW Input Actions: `IA_Attack` (digital), `IA_AltAttack` (digital), `IA_Dodge` (Axis2D from move context), `IA_Steady` (hold, cosmetic), `IA_CarryToggle` retired-candidate REJECTED (carry is always scripted — recorded so no later batch reinvents it). Bindings: LMB/RMB/Space-direction/Ctrl + gamepad X/Y/B/LT. All gated by input mode Gameplay and per-scene enable masks (combat controls simply absent where `bCombatEnabled=false` — no dead prompts). Remap-safe (Batch 1 remapping table extended). Tests T-SYS-B2-10a (mode gating), 10b (remap persistence).

## [SYS-B2-11] — Will Behemoth visual state (MODIFIED: `UWillMutationComponent` + character materials)
`Behemoth_Active` state adds: `M_Will_BehemothPlating` material blend (single parameter collection shared by gameplay mesh and cinematic proxies — one source of truth), rig widen additive, footstep weight audio switch, camera height +4 cm, Heavy strike unlock. Persists in saves from CE_C06_BEHEMOTH_EXPRESSED forward; migration: pre-C06 saves lack the state (correct). Tests T-C06-004 + persistence audit in every later chapter's entry test.
