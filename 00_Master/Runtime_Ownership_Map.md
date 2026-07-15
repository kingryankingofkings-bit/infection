# Runtime Ownership Map — Willpower (Batch 1)

| Data / responsibility | Owner (single source of truth) | Readers | Persistence |
|---|---|---|---|
| Canon-event flags (CE_*), world flags | `UWillCanonStateSubsystem` | ChapterFlow, Objectives, Cutscenes, Dialogue gates, Tests | Saved (UWillSaveGame.CanonFlags) |
| Chapter + scene pointer | `UWillChapterFlowSubsystem` | GameMode, Streaming, UI (chapter titles) | Saved |
| Will transform/health/infection stage | `AWillCharacter` + `UWillMutationComponent` | Camera, UI, AI | Saved (scene-entry granularity) |
| Grace state (position, carried/following, elbow flag) | `AGraceCompanion` | Cutscenes, tests | Saved (scene-entry granularity) |
| Tiger possession | `UWillCanonStateSubsystem` (CE_C01_TIGER_CARRIED) + `AGraceCompanion` attachment | Validation test, cutscenes | Saved; `bDropAllowed=false` |
| Infection timer (display value) | `UWillObjectiveSubsystem` (narrative timer channel) | `UI_HUD_InfectionTimer` | Saved as elapsed seconds |
| Active objective | `UWillObjectiveSubsystem` | UI, ChapterFlow | Saved |
| Input mode (gameplay/cutscene/menu) | `AWillPlayerController` | everything via controller | Not saved (derived) |
| Sequence playback + input lock + skip | `UWillCutsceneSubsystem` | PlayerController, UI | Not saved (cutscenes atomic: saves only at boundaries) |
| Subtitles/captions | Dialogue runner (`UWillDialogueComponent` on ChapterFlow-spawned runner) reading `DT_Subtitles_*` | UI | Settings only |
| Settings (audio/video/input/accessibility) | `UWillSaveSubsystem` profile slot | UI, controller, mix | Saved (separate profile slot) |
| Save slots | `UWillSaveSubsystem` | Menu UI | Disk |
| Streaming (sublevels, Data Layers) | `UWillChapterFlowSubsystem` (requests) → engine streaming | — | Derived from scene pointer |

Rule: no widget, trigger, or sequence writes canon flags directly — all mutations go through `UWillCanonStateSubsystem::SetFlag`, which logs, fires delegates, and enforces the Will-only/§3.3.10 guard invariants (e.g., SYN_KNOWS_WILL cannot be set true before C05).


## Batch 2 ownership additions
| Data | Owner | Readers | Persistence |
|---|---|---|---|
| Combat enable/strike state | `UWillCombatComponent` (on Will) | AI, cutscene subsystem (finishers), audio/VFX | Not saved (scene rows re-derive) |
| Grace vitality | `AGraceCompanion` | follow AI, anim layer, scene logic | Saved (schema v2, uint8) |
| Arthur stance/party membership | `AArthurCompanion` + chapter flow | scenes, save | Saved (schema v2) |
| Continuity object states (flower, map wall, packs) | `UWillCanonStateSubsystem` (`ObjectStates` map) | scenes, set dressing | Saved (schema v2) |
Rule unchanged: all canon-flag writes go through `UWillCanonStateSubsystem::SetFlag` (SYN_KNOWS_WILL guard now permits true from the C05 recognition event onward, and only from that event).
