# SYS-PACKAGE — Build & Packaging Instructions (Batch 1)

## How This Component Fits the Overall Game Build
Turns the project into the runnable artifact the acceptance test requires. Consumes everything; produces `Builds\Windows\Willpower\Willpower.exe`. First required: Batch 1 acceptance. Extended: each batch re-cooks with more maps. Failure symptoms: missing-map black screen (cook list), shader stalls (no PSO cache), or save-path permission errors.

## Prerequisites
UE 5.4.x installed; Visual Studio 2022 (Desktop C++ workload, Windows 10/11 SDK, MSVC v143); ~40 GB free disk.

## Compile (first time)
1. Right-click `C:\Users\Kingr\Music\INFECTION\Willpower\Willpower.uproject` → **Generate Visual Studio project files**. Expected: `Willpower.sln` appears. Failure: check UE file associations (UnrealVersionSelector).
2. Open `Willpower.sln` → configuration **Development Editor | Win64** → Build. Expected: `Willpower.dll` in `Binaries\Win64\`, zero errors. Any error here is logged to `Technical_Risk_Register.md` with the compiler line before any fix attempt (version-drift detection).
3. Launch the editor (F5 or double-click the .uproject).

## Editor-side prerequisites for cooking
All assets from the construction procedures exist; Project Settings already carry the map list and Asset Manager scan roots via the committed `Config/*.ini` (verify Project Settings → Packaging shows the 5 maps; add any new ones per batch).

## Package (Development first, then Shipping)
1. Platforms → Windows → Binary Configuration: **Development** → Package Project → output folder `C:\Users\Kingr\Music\INFECTION\Builds\Dev\`. Expected: `Willpower.exe` + `Willpower\Content\Paks\`. Smoke-run it.
2. Repeat with **Shipping** → `C:\Users\Kingr\Music\INFECTION\Builds\Shipping\`. Shipping strips `WillPower.Debug.*` cvars and logs by design.
3. Record versions: create `Builds\Shipping\BUILD_MANIFEST.txt` with engine version (from `Build.version`), project git/hash state (n/a — not a repo; record archive version instead), date, map list, and SHA-256 of the exe (`Get-FileHash`).

## Runtime locations (Windows)
Logs: `%LOCALAPPDATA%\Willpower\Saved\Logs\Willpower.log`. Saves: `%LOCALAPPDATA%\Willpower\Saved\SaveGames\` (`WillpowerProgress.sav`, `WillpowerProfile.sav`). Crash reports: `Saved\Crashes\` (CrashReportClient enabled by default in Shipping).

## Clean-machine test
Copy `Builds\Shipping\` to a machine (or fresh Windows user profile) with NO UE/VS installed. Install only the packaged prerequisites (`_CommonRedist` VC++ runtime if not already present — the packager stages it). Run `Willpower.exe`. Then execute `Batch_01_Press_Start_Play_Acceptance.md` end-to-end (KBM pass + gamepad pass), collect the log file, verify zero release-blocking errors (`Error:` lines audited; known-benign list must be empty for Batch 1).

## Status
Procedure delivered; execution `BLOCKED_WITH_REASON: engine absent on this machine`.
