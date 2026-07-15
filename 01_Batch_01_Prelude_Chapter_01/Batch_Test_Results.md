# Batch 1 Test Results — honest record (2026-07-11)

## Executed
| ID | Result | Evidence |
|---|---|---|
| T-STAT-001 | **PASS** | Generator output: "Batch 1 anchor coverage: COMPLETE (every non-blank PRE/C01 line maps to a story beat)." 323 anchors / 50 beats / 0 gaps |
| T-STAT-002 | **PASS** | Control-owner column contains only Will/None variants (ledger review) |
| T-STAT-003 | **PASS** | 20 WILL_INACTIVE beats ↔ 5 scripted cutscenes + hybrid segments; every script section exists in the two Cinematics docs |
| T-STAT-004 | **PASS** | CSVs emitted by python csv writer; re-parse clean |
| T-STAT-005 | **PASS (static)** | 16 C++ files complete with includes/null-checks/logging; compile pending engine |

## Blocked (not claimed, not faked)
Every T-PRE-*, T-C01-*, T-SYS-*, T-SAVE-*, T-C01-PERF-*, and the packaged-build suite: **BLOCKED_WITH_REASON: Unreal Engine 5 is not installed on this machine** (verified — see `..\..\00_Master\UE5_Version_Pin.md`). Each blocked test is fully specified and executable verbatim once the engine exists. No test above is marked PASS without recorded evidence; none will be.

## Unblock procedure
1. Install UE 5.4.x per the version-pin protocol. 2. Right-click `Willpower.uproject` → Generate Visual Studio project files → build Development Editor (VS 2022, Win64). 3. Execute editor-construction procedures in the Systems/Chapters docs (assets, tables, sequences). 4. Run the functional suite; record results here (append, never overwrite this section's history).
