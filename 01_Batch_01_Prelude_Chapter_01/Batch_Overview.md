# Batch 1 Overview — Prelude + Chapter 1 (Willpower)

**Batch number:** 1 · **Chapters:** Prelude (PRE), Chapter 1 (C01) — and nothing else (Chapter 2 excluded by mandate).
**Source anchors in scope:** 323 (64 PRE + 259 C01), all beat-mapped (50 beats), zero gaps (machine-validated).

## Systems introduced (all foundational; none deferred)
Game lifecycle (GameInstance/GameMode/PlayerController), canon-state subsystem, chapter/scene flow, cutscene subsystem (input lock + gated skip + boundary-only saves), objective + diegetic infection-timer channel, save/checkpoint with schema versioning + migration, Enhanced Input stack (3 mapping contexts), Will character (movement/camera/carry/infection degradation), Grace companion (never possessable — enforced in code twice), interaction interface + focus component, mutation-as-condition component with canon timing invariants, UI baseline (menus, prompts, subtitles, timer), AI baseline (scripted infected pursuit), audio/VFX baseline, streaming (sublevels + Data Layers), packaging pipeline.

## Systems extended
None (first batch).

## Files expected
See `Batch_File_Manifest.md` (authoritative). Categories: master docs (00_Master, 24 files incl. 5 generated CSVs), UE project skeleton (24 text files: `.uproject`, 4 configs, 2 targets, build rules, 16 C++ files), Batch 1 docs (this folder), validation script.

## Acceptance criteria
Press-start-and-play test per `Batch_01_Press_Start_Play_Acceptance.md`. Engine-execution items are honestly `BLOCKED_WITH_REASON: UE5 not installed` — every blocked item carries its exact execution procedure so the test can be run verbatim on engine arrival.

## Order of work used (per §16)
1 Source mapping ✅ → 2 Entry/exit contracts ✅ → 3 Shared systems ✅ → 4 Data schemas/IDs ✅ → 5–6 Map/terrain/staging specs ✅ → 7 Controls/framework (code) ✅ → 8 Character/AI ✅ → 9 Objectives/interactions ✅ → 10 Dialogue ✅ → 11 Cutscene scripts ✅ → 12 UI ✅ → 13 Audio/VFX ✅ → 14 Save integration ✅ → 15 Asset specs ✅ → 16 Performance budgets ✅ → 17 Tests ✅ (specs; execution blocked) → 18 Canon audit ✅ → 19 File emission ✅ → 20 Packaged build ⛔ blocked (engine absent; procedure delivered).
