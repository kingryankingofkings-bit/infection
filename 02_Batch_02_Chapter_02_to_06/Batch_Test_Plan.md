# Batch 2 Test Plan — Chapters 2–6

Conventions per Batch 1 (`..\01_Batch_01_Prelude_Chapter_01\Batch_Test_Plan.md`): each test lists setup → action → expected → failure criteria; automated where the future engine project permits (functional test maps under `Willpower/Content/.../Tests/`), manual script otherwise. Status of every test in `Batch_Test_Results.md`.

## Chapter 2 — Mindscape
- **T-C02-001** Chapter open → GS_C02_010 walk: control granted, movement-only mask, both inspect points functional. Fail: any combat input live before CS_C02_010.
- **T-C02-002** CS_C02_010 fires on center-street volume; CE_C02_DOPPEL_MET set at 0:20.
- **T-C02-003** Mirror fight: Doppelganger HP floors at 1 (deal 500+ damage — must survive); mirror rules answer per `DT_C02_MirrorRules`; knee input ≥45 s → catch; no input for 90 s → auto-catch. Fail: doppelganger dies, or fight never resolves.
- **T-C02-004** White room: no input path alters CS_C02_030; CE_C02_RELIEF_REFUSED set; hands-restored inserts play.
- **T-C02-005** Return/guilt transition: DL swap street↔white-room clean (no lighting bleed).
- **T-C02-006** Grief trap: forced walk (sprint rejected), nursery threshold refuses crossing, one-way doors, CE_C02_GRIEF_REFUSED.
- **T-C02-007** Horde wave: free kills allowed on unnamed dream bodies; HP-zero → white-flash restart at wave start (not chapter start); 8 kills/60 s → crash sequence.
- **T-C02-008** Arena/power: CE_C02_POWER_REFUSED; chant audio loop; hands-memory inserts in order.
- **T-C02-009** Highway/truth: older-Grace scene plays; CE_C02_ABANDON_REFUSED; no input during 080/090.
- **T-C02-010** Shatter: "DADDY!" audio event; CE_C02_DOPPEL_STANDING_THREAT before shatter.
- **T-C02-011** Wake: three-second reveal subtitles; control returns only in crawl state after CS_C02_120 end. Fail: any control during wake scene.
- **T-C02-012** Apology crawl + embrace: crawl weight 0.4, VO advances per meter, no fail state, CE_C02_GRACE_EMBRACE + CE_C02_BITE_ERASED.
- **T-C02-013** Death/reload inside mindscape → SAVE_C02_MINDSCAPE (dream restart); no mid-mindscape checkpoints exist.
- **T-C02-014** Walk-out: reflection vignette 2.5 s lock at car pinch; CE_C02_REFLECTION_SEEN; SAVE_C02_END written at edge trigger; C03 loads.
- **T-C02-PERF-01** Insights: street + horde ≤16.6 ms; breathing materials ≤2 ms GPU.

## Chapter 3 — Syndicate (all-cinema)
- **T-C03-001** LS_C03_Master chain completes unattended; four shot groups in order; no control anywhere.
- **T-C03-002** Flag order: VECTOR_CONFIRMED → MILES_NAMED → STOPPED_HIMSELF_REPORT → FIND_HIM_ORDER → TAO_SEEDED → GOLD_PIN → ALIVE_ORDER.
- **T-C03-003** Marcus face-lock camera audit: every cut in CS_C03_010–050 conforms (silhouette/rim/hands/over-shoulder).
- **T-C03-004** Mira ends unconvinced: no subtitle/camera implies acceptance ("She believes I'm lying" present verbatim).
- **T-C03-005** Skip rule: skip unavailable on first completion; available per-cutscene after.
- **T-C03-006** SYN_KNOWS_WILL remains false at chapter end.
- **T-C03-007** SAVE_C03_END at boundary; C04 entry state matches contract. **T-C03-PERF-01** cinematic tier ≤16.6 ms.

## Chapter 4 — The Road
- **T-C04-001** Carry-walk: speed 300, sprint rejected, craving pulses cosmetic (no fail state exists).
- **T-C04-002** CS_C04_010 at 400 m; CE_C04_MOMMY_TRUTH.
- **T-C04-003** Dumpster run: sprint force-enable 620; both interacts mandatory; pursuit arrives 2 s post-entry regardless of run time.
- **T-C04-004** Hold-still: IA_Steady gates nothing (release ≠ reveal); scripted pass completes; time-skip at 70 s.
- **T-C04-005** Stealth: crouch-locked; bottle-chime fires on 2nd back-step always.
- **T-C04-006** First kill: 3 landed strikes → finisher lock; CE_C04_FIRST_FREEHAND_KILL.
- **T-C04-007** Flee: no catchable pursuers (pursuit is audio); escape volume ends scene.
- **T-C04-008** Forage chain: 3 blackberry nodes + stone placement mandatory before hunt trigger.
- **T-C04-009/010** Family drawing / shark story: full scripts play; CE flags; story unskippable first play.
- **T-C04-011** Turtle: flip interact single-outcome; CS_C04_040 dialogue verbatim rows; CE_C04_TURTLE_MERCY.
- **T-C04-012/013** Arthur standoff + recognition: scent-cue walk-lock at 40 m; all four shot groups; Arthur invulnerable from first frame; CE flags in order.
- **T-C04-014** Lore scene: rock-cluster trigger; CE_C04_ACCORDS_LORE + STRAIN_NAMED.
- **T-C04-015** Feeder fight: kill strings per script; woman choke locks at 15 s; scripted dip insert fires once.
- **T-C04-016** **RELEASE-BLOCKING INVARIANT:** Long-Armed Feeder cannot be damaged, reached, or killed; always escapes; CE_C04_FEEDER_ESCAPED.
- **T-C04-017** Watch pact: sit interact → CS_C04_090 complete; SAVE_C04_END; C05 opens Will-absent (no control frame between).
- **T-C04-PERF-01** Insights at station flee + fight ≤16.6 ms; PCG ≤8k instances.

## Chapter 5 — Brother and Empire
- **T-C05-001** Syndicate block: five sequences chain with no control; pause works, skip profile-gated.
- **T-C05-002** Miles never leaves the chair (asset+sequence audit).
- **T-C05-003** SYN_KNOWS_WILL flips true frame-matched to "William Power. Willpower." subtitle row.
- **T-C05-004** Flag order: FEEDER_REPORT → STRAINS_CONFIRMED_SYN → WILL_NAMED → MILES_REVEALED → TRANSFUSION_PLAN → ALIVE_TODAY_ORDER → MILES_ACTIVATE_LINE → JONAS_WINDOW.
- **T-C05-005** Marcus face-lock audit (CS_C05_020/030/040).
- **T-C05-006** Voss name-drop present; no Voss content beyond the line (setup guard).
- **T-C05-007/008** Montage legs: three legs + culvert vignette; notebook interact mandatory.
- **T-C05-009** Flower: kneel interact pinch; OBJ-FLOWER-01 attaches and persists; CE_C05_FLOWER + LOOK_LIKE_MOMMY.
- **T-C05-010** Decline: vitality curve deterministic; canteen interacts occur but do not alter outcome (no hydration meter exists — audit).
- **T-C05-011** Collapse: catch window auto-succeeds; CS_HY_C05_020 three parts; Arthur unregisters from party.
- **T-C05-012** Sprint: 680 speed corridor pre-streamed; **no death state exists in HY_C05_030** (audit); gate decel scripted; SAVE_C05_END; hard cut to C06 with no control frame.
- **T-C05-PERF-01** Insights on full sprint: zero streaming hitches >5 ms.

## Chapter 6 — New Ogden
- **T-C06-001/002** Triage + peaches scenes: silent-alarm subtitle row renders; CE flags.
- **T-C06-003** Blake reveal: doorway blocking (Behemoths seal exit); CE_C06_BLAKE_MET + CAPTURE_ORDER.
- **T-C06-004** Behemoth expression: material blend fires in cutscene AND persists on gameplay mesh after; camera +4 cm; Heavy unlocked; CE_C06_BEHEMOTH_EXPRESSED. Persistence re-checked on save/reload.
- **T-C06-005** Fight phase 1: stingers fire on preconditions, each ≤2.5 s; Blake unreachable (intercept, never contact); Blake invulnerable (**release-blocking**).
- **T-C06-006** Cot-turn: phase 2 trigger at 30%/90 s; protective surge fully scripted.
- **T-C06-007** Behemoth finishers: doorframe ×3 states + elbow fold; CE_C06_BEHEMOTHS_DOWN.
- **T-C06-008** Weaver: intercept auto-fires ≤1 frame from Grace-contact trajectory (**no enemy ever touches Grace — release-blocking audit**); finisher framing on Blake per script; CE_C06_WEAVER_KILLED.
- **T-C06-009** "I'm Daddy": eye-line on Grace; 0.8 s subtitle hold; CE_C06_IM_DADDY.
- **T-C06-010** Escape: alarm DL active; route pinches hold; shop door → bell.
- **T-C06-011** Shop scenes: Blake identified chain verbatim; Arthur rejoined roster.
- **T-C06-012** Tunnel: knob order 1-3-press2-4 exact; packs OBJ-PACK-01/02 registered and present in C07 entry save; "left wall" line flagged as carry-over objective.
- **T-C06-013** Report: red cluster persists on `DL_C03_MapState` v2 (verify in C05-office reuse render); SAVE_C06_END; Batch 3 handoff state complete.
- **T-C06-PERF-01** Fight room ≤16.6 ms at phase 2; street escape pre-warmed.

## Systems
- **T-SYS-B2-01a/b/c** Combat: protected-tag untouchable; named-target floor; Heavy rejected pre-Behemoth.
- **T-SYS-B2-02a/b/c** Arthur: possession refused; formation invariants; detach/rejoin.
- **T-SYS-B2-03a/b** Grace vitality determinism; save round-trip (schema v2 migration).
- **T-SYS-B2-08a** Encounter phase-order determinism. **T-SYS-B2-10a/b** input mode gating; remap persistence.

## Regression (Batch 1)
Re-run T-PRE-001…T-C01-020 unchanged. Expected: all green (no Batch 1 API modified; GraceCompanion extension defaults preserve behavior).
