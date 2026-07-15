# Batch 2 Dependency Map

## Upstream (Batch 1 dependencies consumed)
- `UWillCutsceneSubsystem` — plays all 43 Batch 2 sequences (no API change).
- `UWillCanonStateSubsystem` — 60+ new CE_* flags registered (rows appended to flag registry).
- `UWillChapterFlowSubsystem` — chapter chain extended C02→C06; `PlayMontageTransition` first multi-leg use.
- `UWillObjectiveSubsystem`, `UWillSaveSubsystem` (schema v2 — additive migration), input architecture (IMC_Gameplay extended), `AWillCharacter`/`UWillMutationComponent`/`AGraceCompanion` (extended), `IWillInteractable`, MAP_C01_NewBakersfield (C02 wake reuse), MAP_C01_SyndicateOffice (C03/C06 reuse), MAP_C01_DreamCage (C02 arena reuse), CHR proxies Will/Grace/Marcus, Prelude media-plate pipeline (C03 doctrine plates).

## New nodes (registered in `..\00_Master\Master_System_Dependency_Graph.md` / `Master_Content_Dependency_Graph.md`)
| Node | Type | Depends on | Feeds |
|---|---|---|---|
| UWillCombatComponent | C++ component | Input, WillTypes, MutationComponent | Encounters C02/C04/C06+; every later fight |
| AArthurCompanion | C++ character | AIC_Companion, nav | C04–C06 scenes; C07–C23 party |
| BP_Encounter_C06_Hospital | BP framework | CombatComponent, CutsceneSubsystem | Template: all authored fights C07+ |
| Enemy set (Roamer/Feeders/Behemoth/Weaver/Doppelganger/Horde) | BP+BT | CombatComponent damage interface | C04/C06 now; classes reused through C28 |
| MAP_C02_Mindscape (+kit) | Map/content | Mindscape materials, house/cage reuse | C02; C23 return |
| MAP_C04_RoadEast / MAP_C05_HighDesert | WP maps | PCG graphs 4001/5001, camp/hide actors | C04–C05; road grammar for C07+ |
| MAP_C05_SyndicateTower (+ blue corridor/suite) | Map | Marcus/Miles proxies | C05; C10/C12/C16/C22 reuse |
| MAP_C06_NewOgden (+ shop/tunnel) | Map | enemy set, encounter framework | C06; tunnel feeds C07 opening |
| BP_HideDumpster / BP_CampSite / BP_TunnelMechanism | BP actors | Interactable interface | C04–C06; reused C07–C19 |
| M_Will_BehemothPlating (+state) | Material/state | MutationComponent v2 | C06→C28 permanent |
| SM_SynMapWall state v2 (red cluster) | Persistent prop state | DL_C03_MapState | Every later office scene |
| CHR_Miles/Blake/Reginald/Nikki/Jonas/Hank/LongArm proxies | Character content | shared skeletons | C05/C06 now; C10–C24 reuse |

## Initialization-order changes
None. All new systems initialize with their owning map/character per Batch 1's `Initialization_Order.md`; the combat component activates via scene rows, not startup.

## Cross-batch handoff (Batch 3 consumes)
Tunnel state (C07 opens inside it, left-wall rule live), packs OBJ-PACK-01/02, Behemoth plating state, watch-pact relationship state, SYN_KNOWS_WILL=true, red-cluster map state, Voss/Bethany/Tao name seeds, Miles fuse line (dormant until C16).
