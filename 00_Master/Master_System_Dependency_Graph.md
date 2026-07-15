# Master System Dependency Graph — Willpower (Batch 1 systems)

Notation: `A → B` = A depends on B (B must exist/initialize first). All IDs are stable.

```
SYS-BOOT (boot map + startup flow)
  → SYS-GI (UWillGameInstance)
SYS-GI → (engine)
SYS-SAVE (UWillSaveSubsystem) → SYS-GI
SYS-CANON (UWillCanonStateSubsystem: canon-event flags, chapter pointer) → SYS-GI, SYS-SAVE
SYS-CHAPTERFLOW (UWillChapterFlowSubsystem: chapter/scene state machine, transitions) → SYS-CANON, SYS-SAVE
SYS-INPUT (Enhanced Input stack: contexts, actions) → SYS-GI
SYS-PC (AWillPlayerController: input modes, cutscene locks) → SYS-INPUT, SYS-CHAPTERFLOW
SYS-CHAR (AWillCharacter: movement, carry-Grace, infection degradation) → SYS-PC, SYS-MUT
SYS-MUT (UWillMutationComponent) → SYS-CANON
SYS-INTERACT (interaction interface + component) → SYS-CHAR, SYS-UI
SYS-OBJECTIVE (UWillObjectiveSubsystem) → SYS-CANON, SYS-UI
SYS-DIALOGUE (scripted-conversation runner + subtitles) → SYS-UI, SYS-AUDIO
SYS-CUTSCENE (UWillCutsceneSubsystem: sequence play, input lock, skip, state application) → SYS-PC, SYS-CANON, SYS-CHAPTERFLOW
SYS-UI (root HUD, menus, prompts, subtitles, infection timer) → SYS-GI, SYS-INPUT
SYS-AUDIO (mix states, sirens, ambience) → SYS-GI
SYS-AI (baseline infected: perception-lite, scripted pursuit) → SYS-CHAR
SYS-GRACE (AGraceCompanion follow/carried actor — AI-only, never possessable) → SYS-AI, SYS-CHAR
SYS-STREAM (sublevel/Data Layer control) → SYS-CHAPTERFLOW
SYS-CHECKPOINT (autosave points) → SYS-SAVE, SYS-CHAPTERFLOW
SYS-PACKAGE (build/cook/package pipeline) → all runtime systems
```

Cycle check: none (verified by inspection; the only bidirectional-looking pair, SYS-CUTSCENE ⇄ SYS-CHAPTERFLOW, is one-way at init — ChapterFlow owns Cutscene triggering; Cutscene calls back via delegates only).

First-chapter usage: every system above is required by PRE or C01 (Batch 1 may not defer any of them). Later-batch extensions attach to SYS-MUT (new states), SYS-AI (behavior trees/encounters), SYS-STREAM (World Partition evaluation), and add SYS-COMBAT (C06+) without breaking these edges — change control §18 applies.


## Batch 2 additions (C02-C06)
SYS-COMBAT (`UWillCombatComponent`) attached under SYS-INPUT -> SYS-CHAR; feeds SYS-AI (enemy damage interface) and SYS-CUTSCENE (finisher handoff via OnFinisherRequested). SYS-COMPANION extended: AArthurCompanion (parallel to Grace node; same possession-refusal law), Grace vitality states. SYS-ENCOUNTER (`BP_Encounter_C06_Hospital` phased container) sits between SYS-AI and SYS-CUTSCENE. SYS-MUT extended with Sensation_Loss_1 / Behemoth_Expressed states feeding materials/camera/audio/input (Heavy gate). SYS-SAVE schema v2 (party/vitality/object-state fields; additive migration). No Batch 1 edge broken; cycle check still clean (Encounter->Cutscene is one-way, callbacks by delegate). Full node table: `..\02_Batch_02_Chapter_02_to_06\Batch_Dependency_Map.md`.
