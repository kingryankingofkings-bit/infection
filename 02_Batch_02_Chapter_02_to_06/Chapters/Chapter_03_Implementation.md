# Chapter 3 Implementation — "The Syndicate's Web"

## How This Chapter Fits the Overall Game Build
Chapter 3 is the game's first full Will-absent chapter after the Prelude: pure scripted cinema, and the audience's education in how the antagonist actually works (system, not fist). It confirms to the player — never to Will — that New Bakersfield was deliberate (the gray-windbreaker payoff from HY_C01_020), introduces Reginald Vance and Mira Chen as speaking adults of the political plot, names Miles as Marcus's pressure point, and plants the gold pin that the whole mid-game manhunt grows from. Everything is delivered through the cutscene subsystem built in Batch 1; the only new build is the set extension (office map dressing states + the physical map wall prop). Downstream dependents: C05 (same office, same Miles thread), C10–C12 (Reno/Paris machinery shown here as "below floors"), C16 (Miles kills Marcus at this window), C11/C24 (Tao — seeded here in Reginald's head). Entry: C02 exit. Exit: C04 entry (world unchanged for Will; player knowledge massively advanced). Failure symptoms: any full-face memorable shot of Marcus (Character_State_Ledger lock), or Mira's call resolving suspicion (she must end unconvinced). Success: T-C03-001…007.

## Source coverage
16 beats (BEAT-C03-0010…0160) covering SRC-C03-P0001..P0144 — 16 cutscene, 0 gameplay, 0 hybrid. Control owner `None` throughout; Will Present = No on every row.

## Chapter state contract
Entry: CE_C02_* set; chapter pointer C03. Exit: flags CE_C03_VECTOR_CONFIRMED, CE_C03_MILES_NAMED, CE_C03_STOPPED_HIMSELF_REPORT, CE_C03_FIND_HIM_ORDER, CE_C03_TAO_SEEDED, CE_C03_GOLD_PIN, CE_C03_ALIVE_ORDER (all player-knowledge flags; SYN_KNOWS_WILL stays **false** — the Syndicate has a report, not a name, until C05); autosave `SAVE_C03_END` at chapter boundary. Will's physical state passes through untouched (he is walking east during all of this — the C04 opening resumes him mid-walk).

## Scene decomposition (`DT_Scenes_C03`)
| Scene | Beats | Cutscene | Entry trigger | Exit |
|---|---|---|---|---|
| SCN-C03-01 The Web (doctrine montage) | 0010–0020 | CS_C03_010 | Chapter open | Sequence end |
| SCN-C03-02 Reginald Report | 0030–0090 | CS_C03_020 → CS_C03_030 | Auto | Sequence end |
| SCN-C03-03 Mira's Call | 0100–0130 | CS_C03_040 | Auto | Line dies |
| SCN-C03-04 The Gold Pin | 0140–0160 | CS_C03_050 | Auto | Sequence end → C04 |
Chapter plays as one master sequence (`LS_C03_Master`) with four shot groups; skip rule: hold-to-skip per cutscene AFTER first completion of the chapter (same policy as CS_PRE_010).

## Maps and environment
**MAP_C01_SyndicateOffice** (REUSED from Batch 1; extended, not rebuilt):
- New dressing Data Layer `DL_C03_OfficeFull`: the obsidian desk gains three screen props (`SM_SynScreen` ×3 with `MT_SynScreen_Manifests/Casualty/AccordsMap` media materials), leather guest chair, drinks tray with cut-crystal glasses.
- New wall prop **`SM_SynMapWall`** (2.4 m × 1.6 m physical western-territories map under acrylic; pin sockets): red pins ×4 preset (New Monterey, Salinas Refuge, Del Rey, New Bakersfield); animated pin-placement rig for the **gold pin** (unique material `M_Pin_Gold`, 2 cm head — hero prop, closeup-safe). This wall persists to C05/C06 (red cluster added in CS_C06_070) — registered persistent set dressing with state save (`DL_C03_MapState`).
- City-window backdrop: night amber city matte (`MT_SynCity_Night`) replacing C01's fire-horizon variant — C03 is the "clean" city night per manuscript.
- Doctrine-montage media plates (S010 shots): four brief 2D-treatment vignettes (shortage riot board, rerouted convoy map, gate guard, silent radio) rendered as the same emissive-plane treatment as the Prelude media (REUSES the Prelude pipeline; assets MED-C03-001..004).
Lighting: single narrow key on the desk lamp cone; Marcus lit rim-only (face-lock rule); Reginald front-lit (he IS memorable, by design contrast).

## Cinematic implementation
Full scripts (shots, verbatim dialogue, event tracks): `..\Cinematics\Chapter_03_Cutscene_Scripts.md`. Construction per §9.8: sequences under `/Game/Willpower/Cinematics/Chapter03/`; possessables: CHR_Marcus_Proxy, CHR_Reginald_Proxy; Mira is VO-only (voice + phone-screen name card — she is not staged in 3D until C18's New Albany chapters need her; recorded ruling ADL-014).

## Objectives / UI
No objectives (no control). HUD hidden; subtitle channel + chapter title card "CHAPTER 3 — THE SYNDICATE'S WEB". Pause remains available (cutscene-safe pause per Batch 1 subsystem).

## Dialogue
DLG_C03_010…050, manuscript-verbatim for all spoken lines (Marcus/Reginald/Mira). Reginald's private Tao thought is rendered as a 1.2 s insert shot (his eyes over the phone + name whisper-VO "Tao." only — internal narration is not converted to spoken dialogue; the insert carries the knowledge per §6.6).

## AI / Audio / VFX
No AI. AUD-C03-001 office room tone (hidden ventilation hum — manuscript's silence instrument), 002 screen UI blips, 003 encrypted-relay phone shiver, 004 score "web theme" (low, patient). VFX: screen media, glass amber refraction, pin-placement dust.

## Performance budgets
Cinematic scalability tier; frame ≤16.6 ms trivially (single interior). Test T-C03-PERF-01.

## Chapter tests
T-C03-001…007 (`..\Batch_Test_Plan.md`): sequence completion, flag application order, Marcus face-lock camera audit, Mira-unconvinced canon check, skip-rule behavior, save boundary, C04 handoff.
