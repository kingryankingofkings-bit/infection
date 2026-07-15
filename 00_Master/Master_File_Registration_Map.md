# Master File Registration Map — Willpower (Batch 1)

Every project file/system with stable ID, path, type, owner, and registration point. (u) = NEW OUTPUT text file that exists now; (e) = editor-created asset, procedure authored, creation pending engine install.

## Project root — `C:\Users\Kingr\Music\INFECTION\Willpower\` (NEW OUTPUT)
| ID | Path | Type | Registered by |
|---|---|---|---|
| PRJ-UPROJECT | `Willpower.uproject` (u) | Project descriptor | Epic launcher / UBT |
| CFG-ENGINE | `Config/DefaultEngine.ini` (u) | Engine config | Auto |
| CFG-GAME | `Config/DefaultGame.ini` (u) | Game/packaging config | Auto |
| CFG-INPUT | `Config/DefaultInput.ini` (u) | Input config | Auto |
| CFG-TAGS | `Config/DefaultGameplayTags.ini` (u) | Gameplay tags | Auto |
| SRC-TARGET | `Source/Willpower.Target.cs`, `Source/WillpowerEditor.Target.cs` (u) | Build targets | UBT |
| SRC-MODULE | `Source/Willpower/Willpower.Build.cs` (u) + module cpp/h (u) | Runtime module | `.uproject` Modules[] |
| SRC-CORE | `Source/Willpower/Core/*.h/.cpp` (u) | GameInstance, GameMode, PlayerController, subsystems | Module |
| SRC-CHAR | `Source/Willpower/Character/*.h/.cpp` (u) | AWillCharacter, UWillMutationComponent, AGraceCompanion | Module |
| SRC-INTERACT | `Source/Willpower/Interaction/*.h/.cpp` (u) | Interaction interface/component | Module |
| SRC-SAVE | `Source/Willpower/Save/*.h/.cpp` (u) | UWillSaveGame, UWillSaveSubsystem | Module |
| DATA-BEATS | `Content/Willpower/Data/` JSON/CSV imports from `Documentation/00_Master/*.csv` (e) | DataTables | Asset Manager scan path |
| MAP-* | `Content/Willpower/Maps/Boot/MAP_Boot` (e), `Maps/Prelude/MAP_PRE_Cinematic` (e), `Maps/Chapter01/MAP_C01_NewBakersfield` (+4 sublevels) (e), `Maps/Chapter01/MAP_C01_SyndicateOffice` (e), `Maps/Chapter01/MAP_C01_DreamCage` (e) | Levels | DefaultEngine map settings + ChapterFlow table |
| LS-* | `Content/Willpower/Cinematics/...` Level Sequences per cutscene ID (e) | Sequences | Cutscene table `DT_Cutscenes` |
| UI-* | `Content/Willpower/UI/` widgets (e) | UMG | GameMode/HUD class refs |
| IA/IMC-* | `Content/Willpower/Input/` (e) | Enhanced Input assets | `DefaultInput.ini` + PlayerController |
| Cook scan roots | `/Game/Willpower/Maps`, `/Game/Willpower/Data`, `/Game/Willpower/Cinematics` | — | `DefaultGame.ini` [AssetManager] + DirectoriesToAlwaysCook |

## Documentation + tooling (NEW OUTPUTS, exist now)
`Documentation/00_Master/*` (this set), `Documentation/01_Batch_01_Prelude_Chapter_01/*`, `Scripts/Validation/generate_source_anchors.py`.

Full per-file listing with new/modified status: `..\01_Batch_01_Prelude_Chapter_01\Batch_File_Manifest.md` (authoritative for Batch 1).


## Batch 2 registrations
Source (runtime module `Willpower`): `Combat\WillCombatComponent.h/.cpp` (NEW), `Character\ArthurCompanion.h/.cpp` (NEW), `Character\WillMutationComponent.h/.cpp` + `Core\WillTypes.h` (MODIFIED: Batch 2 mutation states), `Character\GraceCompanion.h/.cpp` (MODIFIED: vitality), `Save\WillSaveGame.h` (MODIFIED: schema v2). Tooling: `Scripts\Validation\generate_source_anchors.py` (MODIFIED: C02-C06 beat maps). Documentation: `Documentation/02_Batch_02_Chapter_02_to_06/*` (NEW, authoritative listing in its `Batch_File_Manifest.md`).
