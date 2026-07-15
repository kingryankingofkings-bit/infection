# Batch 1 Press-Start-and-Play Acceptance — Willpower

Status: **BLOCKED_WITH_REASON: Unreal Engine 5 not installed on this machine** (verified 2026-07-11). This document is the executable evidence sheet: run it verbatim after the packaging procedure; fill the Result column; the batch's remaining gate closes when every row passes on a clean machine.

| # | Step | Expected | Result |
|---|---|---|---|
| 1 | Clean machine/profile, packaged Shipping build only | Launches without UE/VS installed | ☐ |
| 2 | Install documented prerequisites only (VC++ redist) | No other installs needed | ☐ |
| 3 | Launch `Willpower.exe` | Boot to MAP_Boot ≤30 s, no crash | ☐ |
| 4 | Startup/legal screens | Title card renders; no debug text | ☐ |
| 5 | Main menu | New Game / Continue(disabled on first run) / Settings / Quit all focusable via KBM AND pad | ☐ |
| 6 | Settings | Volume sliders, subtitle size/background, sensitivity, invert-Y, dead zone, hold/toggle sprint, remapping all function and persist across relaunch | ☐ |
| 7 | Keyboard/mouse full pass + 8 | Gamepad full pass (entire run once each) | All controls per input spec | ☐ |
| 9 | Start New Game | CS_PRE_010 plays; unskippable first run | ☐ |
| 10 | Complete Prelude | All 14 beats present in order (checklist from script); subtitles on | ☐ |
| 11 | Prelude anchors | Spot-audit 10 anchors against shots | ☐ |
| 12 | Transition to Chapter 1 | Title card; dream cold open; control at correct instant (bedroom, post-"Daddy.") | ☐ |
| 13 | Play every C01 scene SCN-01→09 | Scene order enforced; no skips possible | ☐ |
| 14 | Trigger every cutscene | 5 CS + 8 hybrid segments fire at canonical triggers | ☐ |
| 15 | Required interactions | Wake, wardrobe, ring-toss, evening chain, table leg, closet, tiger gate, crawl | ☐ |
| 16 | Required encounter | HY_C01_090 success path + deliberate fail path (stall) → death → retry works | ☐ |
| 17 | Save at each checkpoint | SAVE_PRE_DONE, C01_MORNING, C01_FESTIVAL, C01_EVENING, C01_HOUSE_EXIT, C01_STREETS, C01_END all write (save indicator shows) | ☐ |
| 18 | Reload each save | Correct scene entry, flags, mutation state, timer | ☐ |
| 19 | Pause/resume | Works in gameplay; refused in cutscenes | ☐ |
| 20 | Quit and Continue | Resumes at last checkpoint | ☐ |
| 21 | Complete Chapter 1 | CS_C01_030 → CS_C01_040 → end card | ☐ |
| 22 | Verify C02 entry state | Save inspect: chapter pointer C02 + all 17 CE_C01_* flags | ☐ |
| 23–26 | No missing map/asset/reference; no input lock stuck; no nav dead-end (wall-probe the corridor); no anchor skipped (beat checklist) | Clean | ☐ |
| 27 | Infection timer audit | 57:00/54:12/48:33/44:51 exact at beats | ☐ |
| 28 | Will-only audit | Attempt any possession abuse available to a player: none exists | ☐ |
| 29 | Packaged logs | Zero release-blocking errors | ☐ |
| 30 | Sign-off | Tester, date, build hash recorded here | ☐ |
