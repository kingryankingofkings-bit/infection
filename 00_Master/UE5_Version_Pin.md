# UE5 Version Pin — Willpower

## Machine state (verified 2026-07-11)
Unreal Engine 5 is **NOT INSTALLED** on this machine. Evidence:
- `C:\Program Files\Epic Games\` does not exist.
- Registry key `HKLM\SOFTWARE\EpicGames\Unreal Engine` does not exist.
- `UnrealEditor` is not on PATH.

## Pinned target version
**Unreal Engine 5.4.x** (latest 5.4 hotfix at install time), authored-against baseline for every engine instruction in this walkthrough.

Why 5.4: it is the newest release line the authoring model can specify with verified knowledge of Enhanced Input, World Partition, Data Layers, PCG Framework, MetaSounds, Lumen/Nanite defaults, StateTree, and Sequencer APIs used by this design. Nothing in the Batch 1 design requires a 5.5+ feature.

## Mandatory verification protocol (run at first engine availability)
1. Install Epic Games Launcher → install Unreal Engine 5.4.x (options: **Engine Source not required; include Starter Content OFF; Target Platform: Windows**).
2. Record the exact installed version from `Engine\Build\Build.version` (fields `MajorVersion.MinorVersion.PatchVersion`) into this file, replacing "5.4.x".
3. For every instruction tagged `REQUIRES_VERSION_VERIFICATION` in the batch documents: open the named editor menu/class/node in the installed engine and confirm the name matches; where it differs, record the installed name here and update the referencing document (change-controlled per §18 of the execution mandate).
4. If a version other than 5.4 is installed, run the project generation anyway (the C++ module uses no version-fenced APIs), compile, and log any deprecation warnings into `Technical_Risk_Register.md`.

## Standing honesty rule
Every statement in this walkthrough that depends on engine behavior that could not be executed on this machine is either (a) within the authoring model's verified knowledge of UE 5.4, or (b) explicitly tagged `REQUIRES_VERSION_VERIFICATION` with the verification step. No editor action in this walkthrough is reported as *performed*; editor actions are procedures for the executing agent once the engine exists. Packaged-build test results are `BLOCKED_WITH_REASON: engine absent` until then.
