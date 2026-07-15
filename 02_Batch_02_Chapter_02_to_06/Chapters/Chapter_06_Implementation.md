# Chapter 6 Implementation — "Slugs, Bugs, and the Plants They Love"

## How This Chapter Fits the Overall Game Build
Chapter 6 is Batch 2's climax and the game's first interior boss encounter: the hospital trap. It introduces Dr. Cecilia Blake (the mid-game's active antagonist), the Behemoth and Weaver enemy classes as fought threats (both reused through C28), Will's spontaneous Behemoth expression (permanent visual + rig change — the gray plating persists for the rest of the game), the "I'm Daddy" thematic line, Nikki and the smuggler tunnel (the C07 opening), and the closing Blake→Marcus report that puts the red cluster around the gold pin (payoff of C03's map wall; SYN pressure now has a location). It is also where Will's fourth on-screen strain expression (Brute) is named by Blake mid-fight — the mutation ledger's biggest single-chapter advance. Systems: `UWillMutationComponent` Behemoth state (materials `M_Will_BehemothPlating`, rig widening additive, footstep weight audio switch, camera height +4 cm), boss-encounter framework (`BP_Encounter_C06_Hospital`: phased scripted-combat container — the template for every later authored fight), enemy classes `BP_Feeder_Behemoth` and `BP_Feeder_Weaver`, town escape traversal (guarded-alarm ambience, non-combat), and the shop/tunnel set. Entry: C05 exit (gate standoff hold — hard cut into the doors). Exit: C07 entry (tunnel dark, party = Will+Grace+Arthur below New Ogden; Nikki stays; packs acquired). Failure symptoms: Blake damageable or killable (NamedTarget invulnerable — she must survive to C13+), Grace reachable by enemies (the fight fails BEFORE any enemy contact with the cot resolves — protective interposes are scripted), Behemoth expression missable, tunnel entered without packs. Success: T-C06-001…013 pass.

## Source coverage
16 beats (BEAT-C06-0010…0160) covering SRC-C06-P0001..P0217 in manuscript order — 1 gameplay, 14 hybrid, 1 cutscene (the Blake→Marcus report, Will-absent). Authoritative rows: `..\..\00_Master\Story_Beat_Ledger.csv`.

## Chapter state contract
Entry: CE_C05_* set; Will at hospital doors carrying Grace (Critical_Dehydration, flower wilted — material state swap on OBJ-FLOWER-01); Arthur separated inbound; SYN_KNOWS_WILL true. Exit: flags CE_C06_NURSE_ALARM, CE_C06_IV_PLACED, CE_C06_BLAKE_MET, CE_C06_CAPTURE_ORDER, CE_C06_BEHEMOTH_EXPRESSED, CE_C06_BRUTE_NAMED, CE_C06_BEHEMOTHS_DOWN, CE_C06_WEAVER_KILLED, CE_C06_IM_DADDY, CE_C06_SHOP_REACHED, CE_C06_BLAKE_IDENTIFIED, CE_C06_PACKS_ACQUIRED, CE_C06_TUNNEL_ENTERED, CE_C06_BLAKE_REPORT, CE_C06_RED_CLUSTER; Will mutation state `Behemoth_Active` (adds to Immortal+Weaver+Brute — full ledger row updated); Grace `Recovering` (IV fluids + Nikki's electrolytes); inventory: PACK_ARTHUR + PACK_WILL (contents per manuscript list — object-continuity rows OBJ-PACK-01/02); autosave `SAVE_C06_END` at tunnel seal.

## Scene decomposition (`DT_Scenes_C06`)
| Scene | Beats | Presentation | Entry trigger | Exit | Checkpoint |
|---|---|---|---|---|---|
| SCN-C06-01 Triage | 0010–0030 | HY_C06_010 → CS_C06_010/020 | Chapter open (doors burst) | "Not hurried." footsteps land | SAVE_C06_HOSPITAL (entry) |
| SCN-C06-02 Blake | 0040–0050 | CS_C06_030 (parts A–B) | Auto | "…leash to the beast." | — |
| SCN-C06-03 The Hospital Fight | 0060–0090 | CS_C06_030 (part C) → HY_C06_020/030 | "Stay behind me." | Weaver finisher ends | — (no mid-fight saves) |
| SCN-C06-04 "I'm Daddy" / Escape | 0100–0110 | CS_C06_040 → GS_C06_010 | Fight silence | Shop door volume | SAVE_C06_STREET |
| SCN-C06-05 The Shop | 0120–0150 | HY_C06_035 → CS_C06_050 → HY_C06_040 → CS_C06_060 | Bell jingle | Floor seals | — |
| SCN-C06-06 The Report | 0160 | CS_C06_070 | Auto (Will-absent) | Red cluster set → C07 | SAVE_C06_END (boundary) |

## Maps and environment
**MAP_C06_NewOgden** (NEW — persistent; walled market town, playable footprint deliberately small: hospital block, market street ×2 (200 m guided loop), shop):
- `SUB_C06_Hospital`: converted-storefront clinic — steel counter, curtain bays, cot, IV cabinet, breakable drywall section (Behemoth head panel `BP_BreakWall_C06`), metal cabinet (fold-state mesh swap), doorframe with hinge-tear state, hall. Fight arena is one room: 9×7 m, all destructibles pre-authored (no chaos physics — deterministic states, per canon beats).
- `SUB_C06_MarketStreet`: escape route — pharmacy/salvage-stall dressing, alarm speaker actors, civilian panic proxies (flatten-to-wall loops), guard silhouettes at excluded side streets (route pinching, no combat).
- `SUB_C06_Shop`: the hero set — crowned-slug sign (`SM_C06_ShopSign`, verbatim text), jar walls (instanced `SM_JarSet` ×8 variants), blue-lamp mushroom trays (emissive `M_Mushroom_Glow`), counter, bench, plastic-strip curtain, burlap rack, false floor panel with four knobs (`BP_TunnelMechanism` — animated knob sequence 1st/3rd/press-2nd/last, iron clunk audio), screaming shelf track, stair mouth with cold-air fog volume.
- `DL_C06_Alarm` (post-fight dressing state: sirens, movement), `DL_C06_Sealed` (post-tunnel).
- Blake report scene reuses `SUB_C05_Office` + the C03 map wall (`SM_SynMapWall`): red-cluster pin event is a persistent state change on `DL_C03_MapState` (wall now shows gold pin + red cluster in every later chapter).

## Gameplay implementation micro-steps
### HY_C06_010 Doors burst + triage (0010–0020)
1. Hard cut from CS_C05_080: control for 6 m sprint-carry into doors (impact anim scripted) → input lock → CS_C06_010 (nurse read, silent-alarm click — audible only via Will-hearing mix layer AUD-C06-002, subtitle-flagged "[a switch clicks under the counter]"), cot lay-down, IV placement, "Come on, baby girl. Drink it in.", nurse exit-too-fast. CE_C06_NURSE_ALARM + CE_C06_IV_PLACED. Test T-C06-001.
2. CS_C06_020 bedside scene ("Did we make it to the safe city?" / peaches line / footsteps not hurried — dread cue: footstep audio deliberately slow-tempo against rising score). Test T-C06-002.
### CS_C06_030 Blake reveal → capture order → expression (0040–0060)
Three-part sequence, input locked throughout; full script in Cinematics doc. Part A doorway reveal (Blake + two Behemoths; collector's-look framing: slow push on her eyes, Will framed as exhibit). Part B the order ("Take him alive… And take the child. She's the leash to the beast."). CE_C06_BLAKE_MET + CE_C06_CAPTURE_ORDER. Part C Behemoth expression: skin-tightening material blend (3.5 s, macro inserts on forearms), rig widen additive, "Stay behind me.", the dismissive wave, "I'll say this once. Don't.", stance drop → match-cut to combat idle → control. CE_C06_BEHEMOTH_EXPRESSED; `Mutation.AdvanceTo(Behemoth_Active)`. Tests T-C06-003/004.
### HY_C06_020 Two-Behemoth fight (0070–0080)
1. `BP_Encounter_C06_Hospital` phase 1: both Behemoths active. Behemoth AI: slow closes, rib-clinch grab attempts, heavy jabs (telegraphed 0.6 s). Will's kit: standard strikes + new heavy-frame damage; canonical set pieces fire as interleaved scripted stingers when their preconditions occur — wrist-steer (parry input during close), palm-deflect jab→drywall (deflect input during jab), shoulder-entry→cabinet (dodge-in during clinch attempt); each stinger ≤2.5 s, control returns after. Blake observation inserts ("Weaver too." / "Brute too. What are you?") fire off stinger completions — she stands in a no-combat volume (unreachable; approach attempts trigger Behemoth intercept, never contact).
2. Phase 2 (Behemoth A at 30% or 90 s): A turns to the cot → forced camera pull → input lock → CS_HY_C06_020 protective-surge: cross-room-between-heartbeats traversal, throat grip, "No." (barely human), rib break + Immortal reclose (pain-and-repair-same-wires VFX), doorframe drive ×3, hall throw; second Behemoth charge → elbow skull-fold finisher. CE_C06_BEHEMOTHS_DOWN. Tests T-C06-005/006/007.
### HY_C06_030 Weaver intercept (0090)
1. Curtain slit → Weaver darts for Grace: intercept is a Weaver-reflex auto-catch (no QTE — Will's body moves before Will does; the player experiences it as granted, per canon) with control returning for a 12 s duel: eye-rake dodge (scripted head-snap), forearm break on grapple input, knee-spasm hit (scripted stagger), second lunge at Grace → auto-catch → input lock → CS_HY_C06_030 finisher (face-first, once — tile crack — twice, silence; framed on Blake's watching face at the second impact, not the impact: restraint law). "You adapted mid-fight." CE_C06_WEAVER_KILLED. Tests T-C06-008.
### CS_C06_040 "I'm Daddy" (0100)
IV peel (careful hands macro — panic-gentleness contrast), Blake's thinned confidence, "You don't understand what you are." / "Yes, I do. I'm Daddy." (delivered looking at Grace, not Blake — binding camera note), step over the fallen Behemoth, groan, move. CE_C06_IM_DADDY. Test T-C06-009.
### GS_C06_010 Escape to the shop (0110)
1. Carry-state traversal, hall → street → market loop (300 m guided; DL_C06_Alarm active: sirens finding voices, civilians flattening, guard-pinched side streets). Objective OBJ_C06_040 "Slugs, Bugs, and the Plants They Love" (verbatim shop name as objective text — Arthur's only gift).
2. Shop-door interact → bell jingle → HY_C06_035/CS_C06_050. Test T-C06-010.
### CS_C06_050 The shop (0120–0130)
Nikki intro ("That'd be trouble."), bench lay-down (Grace's "Daddy?" easing the grip — scripted grip-release beat), cup + powder, Arthur reads the gray ("That's a Behemoth trait."), the trap recounted, **"Woman. Glasses?"** → Blake identified, Flagstaff history, "Most doctors cut to heal. Blake cuts to explore." / "…the most interesting thing she's ever seen." CE_C06_SHOP_REACHED + CE_C06_BLAKE_IDENTIFIED. Test T-C06-011.
### HY_C06_040 Back room + tunnel (0140–0150)
1. Siren → Nikki locks up (scripted) → follow to back room; Grace's "I can walk" vignette (three steps, knees give, Will lifts — scripted; the mercy beat).
2. `BP_TunnelMechanism` knob sequence (Nikki-operated, camera insert), shelf-track scream, stair reveal + cold fog; pack handoff (PACK contents itemized in subtitle-free prop pass + Nikki's verbatim list line); "Stay along the left wall… the tunnel has traps." (C07 setup line — flagged as objective carry-over), Arthur's shaking-then-steady light, "Dark's better than Blake."; descent interact (Will ducks, plating scrapes stone — audio AUD-C06-014) → floor seals → darkness. CE_C06_PACKS_ACQUIRED + CE_C06_TUNNEL_ENTERED. Test T-C06-012.
### CS_C06_070 The report (0160 — WILL_INACTIVE_CUTSCENE)
Marcus + tablet-Blake; verbatim report; "Name." / "Nikki…"; red cluster set around the gold pin (map-wall state event — persistent); "Document everything." / "I already have." / "Document it better." / "I'll handle the next phase myself."; closing VO-free hold on the map. CE_C06_BLAKE_REPORT + CE_C06_RED_CLUSTER → chapter card "CHAPTER 7 — THE BREAKING POINT" → SAVE_C06_END → Batch 3 handoff. Test T-C06-013.

## Objectives
OBJ_C06_010 "Get her help" · 020 "Stay behind me" (fight — objective text is Will's own line) · 030 "Get her out" · 040 "Slugs, Bugs, and the Plants They Love" · 050 "Down". Mandatory order.

## Dialogue
DLG_C06_010…100, manuscript-verbatim (nurse, Grace's peaches line, every Blake line, Nikki's entire register, the report). "I'm Daddy" is subtitle-emphasized (no styling change — timing only: 0.8 s hold after). Tables: `..\Cinematics\Chapter_06_Cutscene_Scripts.md` → `DT_Subtitles_C06`.

## AI
`BP_Feeder_Behemoth` (NEW): heavy melee BT — close/grab/jab set, telegraph discipline, cot-turn scripted event hook. `BP_Feeder_Weaver` (NEW): darter BT — curtain entry, Grace-seek priority (only ever reaches scripted catch points), precision-counter melee. Blake: no AI (staged possessable + no-combat volume). Guards/civilians: ambient loops only.

## Performance budgets
Fight room ≤16.6 ms with 2 Behemoths + destructible states + Blake (cap 4 characters); market escape streaming pre-warmed at fight end; tunnel is the recovery scene. Test T-C06-PERF-01 (Insights at phase 2 + street escape).

## Chapter tests
T-C06-001…013 + PERF in `..\Batch_Test_Plan.md`. Key invariants: Blake invulnerable/unreachable, no enemy ever contacts Grace (interpose audit), Behemoth plating material persists post-C06 in every save, knob sequence order exact (1-3-press2-4), packs present in C07 entry save, red cluster present on map wall in all later office scenes.
