# Batch 1 Component Instructions — Core Runtime Stack

Template per §10 of the execution mandate. All C++ files referenced here EXIST at the stated paths (complete, not fragments). Editor procedures are deterministic steps for the executing agent once UE 5.4.x is installed.

---
# SYS-CANON — UWillCanonStateSubsystem
## How This Component Fits the Overall Game Build
The single source of truth for "what has canonically happened." Every objective gate, scene gate, cutscene event track, dialogue availability, and save write reads or writes here. It solves the drift problem: canon timing rules (Syndicate-knowledge §3.3.10, Accelerate §3.3.7) are enforced in one choke point, so no Blueprint can accidentally break the book. Callers: scene rows, sequences, interactables. Callees: none (leaf authority). Data owned: flag set. First used: Prelude exit flag. Extended: every later batch adds flags, never semantics. Init: GameInstance creation. Save-relevant: fully serialized. Failure looks like: gates refusing valid progress (missing flag) or the error log `REJECTED flag write` (invariant defense working). Validated by unit-style functional test T-SYS-001.
## Requirement
No-skip traceability demands machine-checkable canonical state; the ledgers' CE-IDs must exist at runtime.
## Source and Canon Link
All beats; invariants from canonauthority.md §3.3.7/§3.3.10.
## Technical Ownership
Module `Willpower`, class `UWillCanonStateSubsystem` (GameInstance subsystem). Files: `Source/Willpower/Core/WillCanonStateSubsystem.h/.cpp` (NEW).
## Data Contract
`ActiveFlags: TSet<FName>` (persisted via save array); delegate `OnCanonFlagChanged(FName,bool)`.
## Construction Procedure
1. Compile the module (file already present). Verify: class appears under Project Settings → no action needed (subsystems auto-register). Failure: compile errors → check Build.cs dependency list (already correct).
2. In-editor validation: PIE console `Willpower.DumpFlags` (Batch 2 adds the cvar; Batch 1 uses log lines). Verify log line `CanonState: <flag> = true` on Prelude completion.
## Wiring
Sequences call SetFlag via event-track endpoints; scene rows via ChapterFlow; saves via SaveSubsystem.
## Tests / Completion Gate
T-SYS-001: set/clear/query round-trip; invariant rejection of SYN_KNOWS_WILL pre-C05. Complete when the packaged build logs the full C01 flag chain in order.

---
# SYS-CHAPTERFLOW — UWillChapterFlowSubsystem
## How This Component Fits the Overall Game Build
The spine that makes a 29-chapter linear game navigable, resumable, and un-breakable: chapter pointer + data-driven scene state machine with RequiredFlags gates (anti-sequence-break) and ExitFlags application. Callers: triggers, cutscene-finished handlers, save hydration. Callees: CanonState, CutsceneSubsystem. Owns: chapter/scene pointers, mirrored Will state for saves. First use: boot→Prelude→C01. Extended: one `DT_Scenes_CXX` per later chapter. Failure: "scene blocked" errors (gate working) or wrong-scene resume (row misconfig). 
## Technical Ownership / Files
`Source/Willpower/Core/WillChapterFlowSubsystem.h/.cpp` (NEW); struct `FWillSceneRow` in `Core/WillTypes.h`; content: `DT_Scenes_PRE`, `DT_Scenes_C01` DataTables + `BP_WillFlowConfig` (editor-created).
## Construction Procedure (editor)
1. Content Browser → Miscellaneous → Data Table → row struct `WillSceneRow` → name `DT_Scenes_C01` at `/Game/Willpower/Data/`. Verify: struct selectable (compiled module). 
2. Fill rows per the scene table in `..\Chapters\Chapter_01_Implementation.md` (RequiredFlags/ExitFlags exactly as the entry/exit ledger).
3. Create `BP_WillFlowConfig` (Blueprint, parent Actor, placed in each map OR a GameInstance-init object — chosen: an Actor placed in MAP_Boot + each chapter map): on BeginPlay → `RegisterSceneTable(Chapter01, DT_Scenes_C01)` and `RegisterCutscene(...)` for each sequence soft reference; binds `OnSceneChanged` to open maps via `Open Level (by Name)` when the chapter pointer changes.
4. Verify: PIE from MAP_Boot → New Game reaches SCN-PRE-01 (log `Flow: scene -> SCN-PRE-01`).
## Tests / Completion Gate
T-SYS-002 (gate rejection: force-enter SCN-C01-07 without house-exit flags → refused). Complete when full PRE→C01 chain runs in order in PIE and resumes correctly from each checkpoint.

---
# SYS-CUTSCENE — UWillCutsceneSubsystem
## How This Component Fits the Overall Game Build
Enforces the three hardest mandates mechanically: full input lock during every Will-inactive beat, no saves mid-cutscene, skip only on repeat viewings (with GoToEndAndStop so state event tracks always fire — a skipped cutscene can never skip canon state). Callers: ChapterFlow, triggers. Callees: PlayerController (input mode), SaveSubsystem (profile skip registry). First use: CS_PRE_010. Failure: input during CS_C01_030 (test T-C01-019 exists precisely for this), or double-play refusal logs.
## Files
`Source/Willpower/Core/WillCutsceneSubsystem.h/.cpp` (NEW). `REQUIRES_VERSION_VERIFICATION`: `ULevelSequencePlayer::CreateLevelSequencePlayer` signature stable in 5.4; verify at engine arrival.
## Completion Gate
All 13 Batch 1 sequences play, lock, apply state, and hand off; skip behavior verified both ways.

---
# SYS-SAVE — UWillSaveSubsystem + UWillSaveGame/UWillProfileSave
## How This Component Fits the Overall Game Build
Scene-granular checkpointing with schema versioning and migration; profile (settings + cutscene-seen) separate from progress so New Game keeps preferences. Callers: checkpoint actors, cutscene boundaries, menus. Callees: CanonState, ChapterFlow (hydration). Failure: Continue greyed (no slot), corrupt-slot log (refuses to guess). Boundary-only writes are enforced inside WriteCheckpoint (refuses during playback).
## Files
`Source/Willpower/Save/WillSaveGame.h`, `WillSaveSubsystem.h/.cpp` (NEW).
## Completion Gate
T-SYS-003: write→quit→relaunch→Continue at every C01 checkpoint; corrupt-file test (truncate slot → Continue unavailable, no crash); schema-version bump dry run.

---
# SYS-PC / SYS-CHAR / SYS-GRACE — Controller, Will, Grace
## How This Component Fits the Overall Game Build
The playable-rule enforcement layer. `AWillPlayerController::OnPossess` refuses any non-Will pawn; `AGraceCompanion::PossessedBy` refuses player controllers — the immutable rule is defended twice in code, making rule 3.1A violations mechanically impossible, not just procedurally forbidden. AWillCharacter carries camera (over-shoulder 380 cm boom), movement (walk 350/sprint 620, mutation-degraded), interaction component, and carry-Grace attachment. No jump (no manuscript action requires it in C01; re-evaluated per chapter — mandate: no control without manuscript justification).
## Files
`Source/Willpower/Core/WillPlayerController.h/.cpp`, `Character/WillCharacter.h/.cpp`, `Character/WillMutationComponent.h/.cpp`, `Character/GraceCompanion.h/.cpp` (all NEW).
## Editor steps
1. Create `BP_WillCharacter` (parent AWillCharacter) at `/Game/Willpower/Characters/Will/`; assign IA_* assets (Input spec doc) + proxy mesh SKM_Will_Proxy; add `CarrySocket` to the proxy skeleton (chest-left, per sling/carry framing).
2. Create `BP_GraceCompanion` (parent AGraceCompanion) with tiger static-mesh child (socket `hand_r`), `bDropAllowed` exposed=false.
3. Create `BP_WillPlayerController` (parent AWillPlayerController); assign the three IMC assets.
4. Per-map World Settings: chapter maps DefaultPawn=BP_WillCharacter; boot/cinematic maps DefaultPawn=None.
## Completion Gate
T-C01-002 (movement/camera), T-C01-013 (tiger), T-SYS-004 (possession refusals: attempt `viewself`/possess console abuse → refused with release-blocking log).

---
# SYS-INTERACT — IWillInteractable + UWillInteractionComponent
## How This Component Fits the Overall Game Build
One interface for every hand Will lays on the world: pickups, doors, the tiger gate, the table leg, the ring-toss booth. Focus = sphere overlap (220 cm) + view cone (60°), 10 Hz; prompts via OnFocusChanged → UI widget. Mandatory gates use CanInteract chaining so canonical order is structural. Failure: prompt ghosting (focus not cleared) or gates passable out of order.
## Files
`Source/Willpower/Interaction/WillInteractable.h`, `WillInteractionComponent.h/.cpp` (NEW).
## Completion Gate
T-SYS-005 focus/priority; T-C01-006 order-locked evening chain.

---
# SYS-OBJECTIVE — UWillObjectiveSubsystem (+ infection timer channel)
## How This Component Fits the Overall Game Build
Linear single-objective display + the diegetic 57:00 countdown (narrative-only; pinned to canon values by event tracks; never a fail timer — CCL-0001/ADL-004). Ticked by GameMode (subsystems lack native tick). Failure: timer drift past a pin (event tracks correct it) or objective text missing (table row).
## Files
`Source/Willpower/Core/WillObjectiveSubsystem.h/.cpp` (NEW); `DT_Objectives_C01` (editor).
## Completion Gate
T-C01-010: HUD shows 57:00 at set; pinned 54:12/48:33/44:51 at the canonical beats; hidden after CS_C01_030 crest.

---
# SYS-UI — Baseline UI/UX/Accessibility
## How This Component Fits the Overall Game Build
Boot→menu→game glue and every readable surface: main menu (New Game/Continue/Settings/Quit), pause, settings (audio sliders, subtitle size/background, camera shake reduction, hold/toggle sprint, sensitivity, dead zone, invert-Y, remapping via Enhanced Input user settings), subtitles with speaker labels, interaction prompt, objective banner, infection timer, death/retry, chapter title cards, loading fades, confirmation dialogs (New Game over save). Subtitles default ON. All widgets read/write UWillProfileSave via SaveSubsystem. Tutorials: three contextual one-line prompts (move/look at bedroom wake; interact at wardrobe; sprint at street) — embedded, non-blocking, honoring story pacing.
## Editor construction
UMG widgets under `/Game/Willpower/UI/`: `UI_MainMenu`, `UI_PauseMenu`, `UI_Settings`, `UI_HUD` (prompt+objective+subtitles+timer children), `UI_DeathRetry`, `UI_ChapterTitle`, `UI_ConfirmDialog`. GameMode adds UI_HUD on chapter maps; MAP_Boot adds UI_MainMenu. Gamepad navigation: default UMG focus paths; every screen fully operable on pad and KBM (test T-SYS-006).
## Completion Gate
Full menu round-trip + settings persistence across relaunch + subtitle rendering in all cutscenes.

---
# SYS-AUDIO / SYS-VFX — Baseline
## How This Component Fits the Overall Game Build
Mix skeleton: SoundClasses (Master/Music/SFX/Dialogue) + profile-driven volumes; sirens as the chapter's signature cue (city-wide layered doppler, CE_C01_SIRENS-gated ambient actor); footsteps by physical surface deferred to Batch 2 (proxy: single concrete set) — recorded, not hidden. VFX baseline: fire rigs (Henderson, skyline), smoke ground-crawl, blood-restrained hit flashes, nightlight star projector, timer glow. Niagara systems listed in the asset manifest with budgets. Accessibility: every critical audio cue (boom, sirens, hunt cry, Grace's whimper) has a subtitle/caption row — caption track `DT_Captions_C01`.
## Completion Gate
Cue-to-caption parity check (T-SYS-007) + mix sliders affecting the correct classes.

---
# SYS-PACKAGE — Build & Packaging
See `..\Packaging_and_Build_Instructions.md` (component-format doc with the full procedure and the clean-machine test).
