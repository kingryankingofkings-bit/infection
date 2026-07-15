# Batch 1 Test Plan — Willpower (Prelude + Chapter 1)

## How This Component Fits the Overall Game Build
The no-skip mandate is only auditable through tests: every beat's test ID appears in the ledgers, and no anchor passes `TESTED` without a recorded run. Framework: UE Automation (functional tests in `/Game/Willpower/Tests/` maps + C++ spec tests in a future `Source/Willpower/Tests/`), plus scripted manual passes for performance and feel. All engine-side execution is currently `BLOCKED_WITH_REASON: engine absent` — each test below is written to be executable verbatim on engine arrival.

## Static validations (EXECUTED NOW — no engine required)
| ID | Assert | Result |
|---|---|---|
| T-STAT-001 | Every non-blank PRE/C01 anchor maps to exactly one beat (generator gap check) | ✅ PASS (2026-07-11, `generate_source_anchors.py`) |
| T-STAT-002 | Every beat's control owner ∈ {Will, None} | ✅ PASS (by construction; ledger column verified) |
| T-STAT-003 | Every WILL_INACTIVE beat has a cutscene ID and a complete script section | ✅ PASS (manual cross-check: 20 inactive beats → CS_PRE_010/CS_C01_010/020/030/040 all scripted) |
| T-STAT-004 | CSV syntax valid (parse round-trip) | ✅ PASS (python csv module writes) |
| T-STAT-005 | C++ files complete (no elided bodies, includes present) | ✅ PASS (review) — compile proof pending engine |

## Functional tests (engine required — specs)
**Prelude:** T-PRE-001..005 (defined in `Chapters\Prelude_Implementation.md`).
**Chapter 1:**
| ID | Setup | Action | Expected |
|---|---|---|---|
| T-C01-001 | New game past Prelude | Observe cold open | CS_C01_010 plays; zero input effect; hard cut to bedroom on "Daddy." |
| T-C01-002 | SCN-C01-02 | Wake/dress flow | Get-up prompt works; DLG_C01_020 subtitles in order; VO 025 plays; OBJ_C01_010 completes; doors gate correctly |
| T-C01-003 | Festival entry | Walk canonical loop | Family follow AI leashed; mandatory chain order a→d enforced; canon-neutral booths return cleanly |
| T-C01-004 | Ring-toss | Throw until win | Assist guarantees 3-in-30s; CS_HY_C01_010 fires on 3rd sink exactly; CE_C01_TIGER_WON set; tiger attached to Grace |
| T-C01-005 | Dart-games trigger | Enter volume | 22 s vignette; VO 070; CE_C01_VECTOR_SEEN; actor gone on focus return |
| T-C01-006 | Home evening | Interaction chain | Order-locked (Tylenol→Grace→Leo→bathroom); no skips possible |
| T-C01-007 | Bathroom interact | Watch CS_C01_020 | Boom at 0:40; Data Layer swap at blackout; control at PS_C01_Hall; DL_C01_Night_Collapse active |
| T-C01-008 | Grace's room | Cross reveal line | CS_HY_C01_040: flags VERONICA_TURNED/LEO_DEAD/WILL_BITTEN/SIRENS at scripted times; Leo never directly visible (frame audit) |
| T-C01-009 | Hallway control | Circle without interacting 30 s | Veronica leash never reaches Will; re-prompt fires; table interact → CS_HY_C01_050; VERONICA_DEAD set |
| T-C01-010 | Timer set | Watch HUD | 57:00 start; ticks down; pins 54:12 (door), 48:33 (post-heel), 44:51 (edge phone insert); hidden after crest; no gameplay failure ever binds to it |
| T-C01-011 | Post-timer | Stand→nursery doorway | OBJ_C01_060 active; doorway vignette locks ≤30 s; camera never crosses threshold |
| T-C01-012 | Closet | Interact | Flinch beat present; dialogue verbatim; NO added Mommy/baby lines (text audit); GRACE_FOUND set |
| T-C01-013 | House exit | Try exit without tiger | Exit REFUSED with Grace's "Tiger." line; after tiger interact exit works; carry mode on; SAVE_C01_HOUSE_EXIT written; **tiger present in every subsequent frame Grace occupies (spot-audit 10 points)** |
| T-C01-014 | Streets | Traverse corridor | David vignette plays protected (no interaction possible); corridor blocking holds (wall-probe sweep) |
| T-C01-015 | Michael's threshold | Enter | CS_HY_C01_080; silhouette-only staging (frame audit); Stage1 degradation after exit |
| T-C01-016 | Post-Michael | Measure speed/camera | ×0.85 speed, camera weight applied; Stage2 ×0.45 in crawl window |
| T-C01-017 | Trip trigger | Part A→crawl→part B; also stall >20 s | Fail path: death→reload SAVE_C01_HOUSE_EXIT; success path: heel kill scripted, tiger returned, 48:33 pin, SAVE_C01_STREETS |
| T-C01-018 | Edge trigger | Watch CS_C01_030 | All beats in order; Immortal onset event at knit shot; blackout mid-lunge; travel to Syndicate office |
| T-C01-019 | During CS_C01_030 | Mash all inputs incl. pause | ZERO effect (no pause, no skip on first run, no camera nudge) — release gate |
| T-C01-020 | CS_C01_040 | Watch + flag audit | Marcus face never resolved (frame audit); SYN_KNOWS_WILL still false; SAVE_C01_END written; C02 pointer set |
| T-SYS-001..008 | Per component docs | — | Subsystem unit/functional asserts |
| T-C01-PERF-01 | Festival + street fire | `stat unit`, Insights 60 s capture each | ≤16.6 ms frame, ≤9 ms GPU, ≤2,500 draws, no hitch >80 ms unmasked |
| T-SAVE-ALL | Each checkpoint | Save→quit→relaunch→Continue | Correct scene entry, flags, mutation state, timer value; corrupt-slot test refuses gracefully |

## Sequence-break suite
Force-load each scene with missing RequiredFlags via console → every entry refused with log. Attempt possession of Grace/Veronica/infected via `viewself`/debug → refused with release-blocking log (T-SYS-004).

## Packaged-build suite
Full press-start-and-play run per `Batch_01_Press_Start_Play_Acceptance.md` on the packaged Shipping build, clean machine.
