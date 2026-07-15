# Prelude Implementation — "The Fall and the Treaty"

## How This Chapter Fits the Overall Game Build
The Prelude is the player's entire education in the world's rules before Will exists on screen: the outbreak, the science (turn speed, frenzy→craving, cattle blood, mutation rumors, the *Immortal* designation), the taxonomy (Bleeder/Feeder/Roamer), and the Accords as a daily choice rather than a cure. Every one of those facts is load-bearing later (the 57-minute timer, Will's anomalous turn, Immortal onset, the New Albany endgame — the Signing hall is the same city Grace enters in Chapter 28). Systems it requires: boot/menu flow, cutscene subsystem, subtitle/dialogue pipeline, chapter transition, and the profile-gated skip rule. It introduces no gameplay controls (Will is absent; control owner is `None` throughout, per the immutable rule). Failure here looks like: player reaches Chapter 1 without the taxonomy/timer knowledge the HUD will later assume. Validated by T-PRE-001…005 plus the canon audit against SRC-PRE-P0001..P0064.

## Source coverage
14 beats (BEAT-PRE-0010…0140) covering SRC-PRE-P0001..P0064 in manuscript order; all `WILL_INACTIVE_CUTSCENE`, control `None`, one master cutscene `CS_PRE_010`. Full rows: `..\..\00_Master\Story_Beat_Ledger.csv`.

## Chapter state contract
- Entry: New Game (clean state). No prior flags.
- Exit: `WORLD_ACCORDS_SIGNED=true`; auto-advance to Chapter 1; autosave `SAVE_PRE_DONE` written after the sequence completes (boundary save). No inventory, health, or mutation state exists yet.

## Scene decomposition
### SCN-PRE-01 — Broadcast Montage (beats 0010–0090)
Location: rendered media surfaces (WNYT studio feed, CDC document, NPR audio, Johns Hopkins document, shortwave radios). Time: Outbreak Day → Year 2. Entry: New Game selected → `MAP_PRE_Cinematic` opens → ChapterFlow enters SCN-PRE-01 → CutsceneSubsystem plays `CS_PRE_010` (montage section, shots S010–S090). Player control: none (input mode CutsceneLocked; only hold-to-skip is mapped, honored only if profile marks CS_PRE_010 completed). Exit: sequence reaches the Signing section marker.
### SCN-PRE-02 — The Signing (beats 0100–0140)
Location: `SET_PRE_SigningHall` (New Albany hall greybox: scavenged oak table, bullet-pocked window, rope line beyond). Time: signing day, Year 2. Full 3D staged scene inside the same sequence (shots S100–S140). Exit: sequence end event track fires → CanonState `WORLD_ACCORDS_SIGNED=true` → ChapterFlow `AdvanceToChapter(Chapter01)` → fade to Chapter 1 title card → `MAP_C01_NewBakersfield` opens. Save behavior: `SAVE_PRE_DONE` boundary autosave. Failure/recovery: none possible (no player agency); a crash resumes at New Game or the autosave.

## Map and environment construction (MAP_PRE_Cinematic)
1. Editor: **File → New Level → Empty Level**; save as `/Game/Willpower/Maps/Prelude/MAP_PRE_Cinematic`. Verify: asset exists at that path.
2. World Settings → GameMode Override: none (global `WillGameModeBase` applies); Default Pawn: none (no spawn — cinematic map).
3. Build `SET_PRE_SigningHall` from greybox primitives (procedure + dimensions in `..\Batch_Asset_Manifest.md`, asset SET-PRE-001): 14 m × 9 m hall, 4.5 m ceiling, one 6 m window wall with bullet-pocked glass decal placeholder, oak table 2.4 m × 1.1 m centered, two chairs, rope-line stanchions outside the window, crowd-silhouette cards at 12–18 m.
4. Lighting: single Directional (late-afternoon 6,500 K, intensity 4 lux through window), SkyAtmosphere, ExponentialHeightFog (density 0.02), one Rect Light bounce fill (2,000 cd) — cinematic still-life budget; no dynamic time of day.
5. Media surfaces for the montage: 5 static-mesh planes off-stage, each with a proxy emissive material (`M_PRE_Media_Proxy`) targeted by the sequence camera per shot (production replaces with composited 2D plates per asset spec MED-PRE-001..005).
6. Place `LS_CS_PRE_010` Level Sequence actor; assign to CutsceneSubsystem registration via `BP_WillFlowConfig` (soft reference, ID `CS_PRE_010`).
7. NavMesh: none (no pawns). Collision: blocking floor only. Performance: target < 2 ms GPU scene (trivial).
8. Data table `DT_Scenes_PRE` rows: `SCN-PRE-01` (EntryCutsceneId=CS_PRE_010, bCheckpointOnEntry=false), `SCN-PRE-02` (structural row; the sequence spans both scenes — row exists so ledger scene IDs resolve 1:1 in the flow debugger).

## Cutscene
Complete script with all shots, cameras, dialogue, subtitles, audio, and state changes: `..\Cinematics\Prelude_Cutscene_Scripts.md` (CS_PRE_010, 14 shots, ~6.5 min target).

## Tests
| ID | Assert |
|---|---|
| T-PRE-001 | New Game → CS_PRE_010 plays from shot S010; broadcast dialogue lines DLG_PRE_010 render as subtitles with correct speaker labels; input (move/look/interact) produces zero effect |
| T-PRE-002 | Science beats (S040–S070) present CDC/NPR/JH content verbatim-or-faithful per script; "Immortal — rumored only" line present |
| T-PRE-003 | Taxonomy + Accords shortwave beats present; the word "Choose." lands as scripted |
| T-PRE-004 | Signing scene: tremor insert shot, steady-hand exchange, page-by-page signing, "tomorrow" exchange all present in order |
| T-PRE-005 | Sequence end sets WORLD_ACCORDS_SIGNED, writes SAVE_PRE_DONE, opens Chapter 1; skip is refused on first run and honored (with all event tracks fired via GoToEndAndStop) on second run |
Status: specs complete; execution `BLOCKED_WITH_REASON: engine absent`.
