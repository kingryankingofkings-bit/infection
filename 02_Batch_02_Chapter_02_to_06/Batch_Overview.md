# Batch 2 Overview — Chapters 2–6

**Chapters:** C02 The Doppelganger · C03 The Syndicate's Web · C04 The Road · C05 Brother and Empire · C06 Slugs, Bugs, and the Plants They Love
**Source anchors:** 1,209 manuscript lines (C02: 212, C03: 144, C04: 311, C05: 325, C06: 217), every non-blank line mapped (validated by `Scripts\Validation\generate_source_anchors.py` — "Anchor coverage COMPLETE").
**Story beats:** 112 (C02: 26, C03: 16, C04: 30, C05: 24, C06: 16) — 14 gameplay, 65 hybrid, 33 cutscene. Will-only rule intact: control owner is `Will` or `None` on all 112 rows.

## Systems introduced
`UWillCombatComponent` (bare-hand melee, finisher-handoff canon locks) · `AArthurCompanion` · boss-encounter framework (`BP_Encounter_C06_Hospital`) · enemy classes (Roamer, Feeder variants, Behemoth, Weaver, Doppelganger, mindscape horde) · mindscape environment kit · hide-object stealth · camp vignette framework · Behemoth visual state on Will.

## Systems extended (change control §18 recorded per component)
`AGraceCompanion` (vitality states) · `UWillMutationComponent` (Behemoth state, sensation-loss flags) · input set (IA_Attack/AltAttack/Dodge/Steady) · chapter-flow montage transitions (multi-leg) · map-wall persistent state (gold pin → red cluster).

## Narrative deliveries
The four mindscape refusals and the standing threat (C02); the Syndicate doctrine, Reginald, Mira, Tao seed, gold pin (C03); Arthur, the Accords lore, first canonical kills, sensation-loss onset (C04); Miles, the transfusion plan, the ALIVE order, the activate-Immortal fuse, Jonas's window (C05); Blake, the hospital fight, Behemoth expression, "I'm Daddy," Nikki, the tunnel, the red cluster (C06).

## Acceptance criteria
All batch gates §14 items 1–19 (item 20 — packaged smoke test — BLOCKED_WITH_REASON: UE5 absent on this machine, see `..\00_Master\UE5_Version_Pin.md`; all engine-executable steps are specified for deterministic execution on engine arrival). Chapter tests T-C02-001…T-C06-013 authored in `Batch_Test_Plan.md`.

## Batch folder contents
Chapters\Chapter_02…06_Implementation.md · Cinematics\Chapter_02…06_Cutscene_Scripts.md · Systems\Component_Instructions_Batch2.md · the §13 manifests, plans, audits, and this overview.
