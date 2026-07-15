# Runtime Initialization Order — Willpower (authoritative for Batch 1)

1. **Engine init** (UE standard; no project hooks before module load).
2. **Module `Willpower` loads** (`FDefaultGameModuleImpl`; no StartupModule side effects in Batch 1).
3. **`UWillGameInstance::Init`** — creates/validates config-backed settings; registers delegate for controller disconnect; seeds logging category `LogWillpower`.
4. **GameInstance subsystems auto-instantiate** (UE creates them with the GameInstance; Willpower ordering handled by explicit `Initialize` dependency calls, not creation order):
   1. `UWillSaveSubsystem` (loads profile settings save slot if present),
   2. `UWillCanonStateSubsystem` (empty state or hydrated from save on Continue),
   3. `UWillChapterFlowSubsystem` (reads chapter pointer; defaults to `Boot`),
   4. `UWillCutsceneSubsystem` (idle),
   5. `UWillObjectiveSubsystem` (idle).
5. **Boot map `MAP_Boot` opens** (`DefaultEngine.ini` GameDefaultMap). GameMode `AWillGameModeBase` in menu mode; `AWillPlayerController` sets Input Mode UI-only; `UI_MainMenu` widget added.
6. **New Game** → ChapterFlow `AdvanceTo(EWillChapter::Prelude)` → open `MAP_PRE_Cinematic` → on BeginPlay, CutsceneSubsystem plays `LS_CS_PRE_010` (input locked; skip = hold-to-skip after first completed playthrough of the same scene, per UX spec).
7. **Prelude end event track** → CanonState `WORLD_ACCORDS_SIGNED=true` → ChapterFlow `AdvanceTo(Chapter01)` → open `MAP_C01_NewBakersfield`.
8. **Chapter map BeginPlay:** GameMode spawns `AWillCharacter` at `PS_C01_Bedroom` PlayerStart tag; PlayerController applies `IMC_Willpower_Gameplay`; ChapterFlow enters SCN-C01-01 (immediately hands to CutsceneSubsystem for the dream cold-open); streaming subsystem ensures `SUB_C01_House` + `DL_C01_Day` active.
9. **Scene progression** is ChapterFlow-driven: each scene's exit condition (objective complete / sequence finished / trigger) advances the scene enum; checkpoint actors request autosave at safe points only (never inside cutscenes; save writes occur on cutscene boundaries per save spec).
10. **Continue** → SaveSubsystem hydrates CanonState + chapter/scene pointer + Will/Grace state → ChapterFlow re-opens the stored map and scene entry point (scene-granular resume, not mid-scene).
11. **Failure/retry** (C01 has death only in HY_C01_090 window if the player stalls the crawl — see chapter doc): reload last checkpoint through the same hydration path.
12. **Shutdown:** SaveSubsystem flushes profile settings; no other teardown side effects.

Any later batch inserting a subsystem must append to this document and to `Master_System_Dependency_Graph.md` in the same change (batch gate).
