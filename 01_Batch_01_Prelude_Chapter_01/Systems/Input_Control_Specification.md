# Input & Control Specification — Batch 1

## How This Component Fits the Overall Game Build
Enhanced Input stack: three mapping contexts owned by AWillPlayerController (Gameplay prio 0, Menu prio 10, CutsceneLocked prio 20 with ONLY hold-to-skip). Every control below is justified by a manuscript action; nothing generic was added (no jump, no crouch, no weapon wheel — Chapter 1 has no such canonical actions). Later chapters extend via new IAs in the same contexts under change control. Failure symptom: any input effect during CS_C01_030 = release-blocking (T-C01-019).

## Input Actions (`/Game/Willpower/Input/`)
| Action | Type | KBM | Gamepad | Triggers/Modifiers | Receiver | Manuscript justification |
|---|---|---|---|---|---|---|
| IA_Move | Axis2D | WASD | Left stick | Dead zone from profile | AWillCharacter::HandleMove | All traversal beats (escape run, house movement) |
| IA_Look | Axis2D | Mouse | Right stick | Sensitivity/invert from profile; degradation scaling | HandleLook | Observation beats (windbreaker vignette, navigation) |
| IA_Sprint | Bool | Left Shift | L3 | Hold or toggle per profile | HandleSprintStart/End | "ran harder", street escape (P0166..P0203) |
| IA_Interact | Bool | E | X/Square | Pressed | HandleInteract -> InteractionComponent | Tiger, closet, table leg, ring-toss, Tylenol chain |
| IA_Pause | Bool | Esc | Start | Pressed | HandlePause / UI | UX baseline (blocked during cutscenes) |
| IA_DialogueAdvance | Bool | E / Space | X/Square | Pressed | Dialogue runner | Scripted conversations line advance |
| IA_CutsceneSkip | Bool (Hold 1.5 s) | Esc hold | Start hold | Hold trigger | CutsceneSubsystem::RequestSkip | UX; profile-gated |
| IA_UINavigate/Confirm/Back | UMG defaults | Arrows/Enter/Esc | DPad/A/B | — | UMG | Menus |

## Mapping contexts
- `IMC_Willpower_Gameplay`: Move, Look, Sprint, Interact, Pause, DialogueAdvance.
- `IMC_Willpower_Menu`: UI set only.
- `IMC_Willpower_Cutscene`: CutsceneSkip only. (Pause intentionally unmapped during cutscenes — atomicity; T-C01-019.)

## State gating
Carry-Grace: Interact disabled (both hands full — SRC-C01-P0165); Sprint allowed (canon: he runs while carrying her). Infected_Stage1: move speed x0.85, camera weight 0.825. Infected_Stage2: speed x0.45 crawl window, look weight 0.625. Controller disconnect -> auto-pause (gameplay only; cutscenes continue — no state can be lost). UI focus recovery: on any input-mode switch the controller clears and re-applies contexts (already implemented in code).

## Editor construction
1. Create the 8 IA assets + 3 IMC assets at `/Game/Willpower/Input/` (types per table).
2. IMC_Gameplay: bind KBM + pad per table; add Dead Zone modifier (profile-driven via `UEnhancedInputUserSettings` — `REQUIRES_VERSION_VERIFICATION`: user-settings API surface in the installed 5.4 hotfix; fallback: apply dead zone in HandleMove).
3. Assign IMCs on BP_WillPlayerController; IAs on BP_WillCharacter.
4. Remapping UI: Enhanced Input user settings screen in UI_Settings (keyboard + pad rebind, conflict detection on).

## Tests
T-SYS-008 per-action firing matrix (KBM + pad); T-C01-016 degradation curves; T-C01-019 cutscene lock; disconnect/reconnect on pad pull mid-street-run.
