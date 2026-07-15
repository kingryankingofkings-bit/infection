# Chapter 1 Cutscene & Hybrid-Sequence Scripts

## How This Component Fits the Overall Game Build
These sequences carry every Chapter 1 beat that must not be player-mutable: the dream, the turn, the kill, the near-attack, the Immortal onset, and the antagonist reveal. They are played by `UWillCutsceneSubsystem` from scene rows / trigger calls, lock input at the exact canonical moments, apply canon flags and mutation states via event tracks, and hand control back to Will only when he is canonically active again. Downstream: every later chapter's grief anchors (Leo's cap, the tiger, "Just Daddy") originate here. Failure appears as input passthrough, wrong flag timing, or the timer values missing their canon pins. Validation: T-C01-001, 007–010, 012, 015, 017–020.

Common header values (stated once): all sequences live under `/Game/Willpower/Cinematics/Chapter01/`; input lock = CutsceneLocked; skip = profile-gated (never on first viewing); saves = boundary-only; subtitles from `DT_Subtitles_C01`. Dialogue is manuscript-verbatim; interior thought is VO.

---
## CS_C01_010 — "The Cage" (BEAT-C01-0010; SRC-C01-P0001..P0006)
Location MAP_C01_DreamCage · Duration 0:50 · Characters: Will (dream), Brazilian Opponent, crowd (audio+silhouettes). Entry: chapter map open. Exit: hard cut to bedroom, SCN-C01-02.
- **S010 (0:00–0:12):** Black; canvas texture close-up; VO-less. Audio first: leather crack, 20,000-voice surf. Slow tilt up from stained canvas ("bleach and sweat and old blood" — set dressing note: stains, not gore).
- **S020 (0:12–0:30):** Ring-side 50 mm: Will slips the jab, buries the left hook under the ribs; opponent folds with a wet gasp (impact frame-hold 3 frames). White lights flare. Crowd chant builds: "Will Power — Will Power —" wearing smooth into one animal sound.
- **S030 (0:30–0:44):** Steadicam behind Will stepping in to finish it — raised fist fills frame —
- **S040 (0:44–0:50):** Audio cuts dead. A small voice: **GRACE (V.O.): "Daddy."** Smash cut to black; two frames of ceiling fan. Sequence ends; control granted lying in bed (camera blends to gameplay via matched fan shot).
Event tracks: none (no state). Audio: AUD-C01-001 crowd bed, 002 impact set, 003 chant loop. Note: the chant uses crowd chant only — no music (dream realism).

## CS_HY_C01_010 — Ring-toss stinger (BEAT-C01-0080; P0044..P0049)
Trigger: third ring sinks (BP_RingTossGame). Duration 0:35. Input locks on the third sink exactly.
- Vendor hands down the stuffed tiger; Grace receives it with both arms.
> VERONICA: "That's cheating." / WILL: "That's skill." / VERONICA: "That's a retired professional fighter terrorizing carnival games." / GRACE *(hugging the tiger)*: "Daddy won him fair." / WILL: "Thank you."
- Event tracks: CE_C01_TIGER_WON=true at 0:20; Grace proxy attach `Prop_Tiger` (never detaches except the two scripted beats). Camera: warm 35 mm family two-shot; the tiger gets its own insert (it will matter for twenty-seven chapters). Exit: control returns at booth.

## CS_HY_C01_020 — The Gray Windbreaker (BEAT-C01-0100; P0054..P0061)
Trigger: dart-games volume. Duration 0:22. Camera: rack focus past festival foreground to the man — gloves, no food, no purchases; three touches staged left-to-right (counter → ride handle → food-prep surface), each with a subtle audio "contact" tick.
> WILL (V.O.): "Danger, in Will's experience, almost never walked in snarling. It drifted. It watched. It made itself easy to forget." *(subtitle row 070.01; delivered first-person: "Danger almost never walks in snarling. It drifts. It watches. It makes itself easy to forget.")*
> WILL (V.O.): "Touch. Move. Touch. Move. Leaving something behind, maybe. Or carrying something off."
- Event: CE_C01_VECTOR_SEEN=true. Exit: focus snaps back on Grace's line (gameplay conversation DLG_C01_080 begins): the man is gone when the camera returns — enforced despawn.

## CS_C01_020 — "The Lie of Peace" (BEAT-C01-0130; P0074..P0082)
Trigger: bathroom door interact. Duration 1:05. Location SUB_C01_House bathroom → hall handoff.
- **S010:** Steam; water drums neck and shoulders; eyes shut. VO 100.01: "For a few minutes he let himself have the lie of peace."
- **S020 (0:40):** A low boom rolls the walls (bass-heavy, two blocks off). He goes still. Water sound isolates. Then — thin, distant — a sound like children screaming.
- **S030:** He kills the water; towel; moves. Blackout frame at 1:00: **Data Layer swap DL_C01_Evening → DL_C01_Night_Collapse fires here** (event track), so the hall he steps into is the dark one. Exit: control at PS_C01_Hall, wet-hair material variant on proxy.

## CS_HY_C01_040 — "Her Face Is Wrong" (BEATS 0150–0170; P0087..P0106)
Trigger: reveal line 4 m inside Grace's room. Duration 1:40. **This is the emotional detonation of the game; every framing rule below is binding.**
- **S010 (0:00–0:20):** POV-adjacent push: blue nightlight stars drift on the ceiling; the bed empty; the tiger alone on the pillow (insert). WILL: "Grace?"
- **S020 (0:20–0:45):** The corner. A shape kneeling beside the overturned crib — Veronica's back, shoulders working in small jerking motions. Audio: the tearing sounds, low-mixed, mostly masked by room tone (restraint = dread). WILL: "Ronnie?"
- **S030 (0:45–1:00):** She turns. 85 mm on her face: pupils blown black, mouth a red mess. In her hands, something small and limp beneath a blue knitted cap — **framing law: two seconds maximum, soft focus, low angle; the cap reads, the rest never resolves. Leo is never shown directly.** Will's knees go soft; the sound out of him "with no language in it" (VO-less; actor breath).
- **S040 (1:00–1:15):** Her head cocks, birdlike. Lips peel off her teeth. Then she MOVES — one kneeling frame, then across the room (8-frame traversal; speed reads as wrong, not stylish). Teeth into the left forearm. White flare frame. Will's fist drives into her ribs; the crack registers; **she doesn't flinch — bites deeper.**
- **S050 (1:15–1:40):** The sirens begin outside (city-wide, doppler layers) — CE_C01_SIRENS. Will rips his arm free in a spray; stagger into the hall; the Henderson place lights the living room white-orange through the blinds (fire rig on). VO 115.01: "It wasn't her." Sequence ends with Veronica beginning to crawl into the hall after him → control returns (HY_C01_050 gameplay: reach the coffee table).
- Event tracks: CE_C01_VERONICA_TURNED (0:45), CE_C01_LEO_DEAD (0:55), CE_C01_WILL_BITTEN (1:12, + arm wound material), CE_C01_SIRENS (1:15), Henderson fire actors on (1:20).

## CS_HY_C01_050 — "The Table Leg" (BEATS 0190–0210; P0112..P0131)
Trigger: coffee-table interact. Duration 1:35.
- **S010 (0:00–0:20):** She lunges; his fingers close on the table leg; it tears loose; the swing — hips first, shoulder behind it, no hesitation anywhere in it (single unbroken 40 mm arc). The crack. She drops. The leg rolls out of his grip (physics-scripted roll, comes to rest in frame).
- **S020 (0:20–0:55):** He sits down hard. Blood off the forearm. Sirens; more explosions punch the night. Locked wide shot holds 12 full seconds — nobody moves. VO 120.01–120.02 (refusal loop, first-person adaptation of P0120): "My brain kept trying to restart the moment. To find the branch where she'd only been sick. Where all of it could still be undone if I just stood up and walked back to bed." Audio: nursery mobile creak, single; the formula bottle insert (pale thread across the carpet).
- **S030 (0:55–1:20):** The arm. Insert: four deep punctures; down in the wound, something pale gleams. WILL: "Fuck." VO 125.01: "Everyone knew the public number. One hour, bite to total takeover. The clinics put the average at forty-seven minutes." Phone insert: he sets 57:00 anyway. The red numbers hold for a breath. Then start down.
- **S040 (1:20–1:35):** He gets to his feet (match cut to gameplay stance). Event tracks: CE_C01_VERONICA_DEAD (0:12), CE_C01_TIMER_SET + `StartInfectionTimer(3420)` (1:18 — HUD widget fades in on the tick), objective → OBJ_C01_060 "Find Grace" (1:30).

## CS_HY_C01_060 — Nursery Doorway (BEAT 0230; P0137..P0140) — 0:30
Trigger: nursery doorway volume. Camera never crosses the threshold: overturned crib, star mobile turning (creak loop), the blue cap on the floor, stained dark (2 s max). Will doubles and vomits (frame favors his back). VO 135.01: "Eleven pounds, three ounces. His arms ached with the memory of holding something that was no longer there to hold." (delivered: "Eleven pounds, three ounces. My arms still knew the weight.") Exit: control returns facing Grace's room; a whimper cue plays (audio-led approach to the closet).

## CS_HY_C01_070 — The Closet (BEAT 0240; P0141..P0154) — 1:20
Trigger: closet interact. The door opens slowly (player initiated; scripted from the first inch).
- Grace curled in the back corner, arms locked around herself. She sees him — **and flinches against the wall** (hold this beat; it "hurt worse than the bite").
> WILL *(forcing softness)*: "It's me. It's Daddy, baby. Just Daddy."
- She looks from the blood to his mouth, then up into his eyes — checking for Daddy (insert on her eyes; his held still). Then she throws herself into his arms. He catches her one-armed, cheek in her hair.
> WILL: "We have to go. Right now. Be brave for me."
- She nods. **She does not ask about Mommy. She does not ask about the baby.** (No added lines. Ever.) VO 140.09: "Some part of him understood she already knew enough." Event: CE_C01_GRACE_FOUND. Exit: control returns; dress/coat/tiger gameplay chain.

## CS_HY_C01_080 — Michael's Threshold (BEAT 0280; P0173..P0181) — 0:40
Trigger: threshold volume. The door hangs off one hinge (splintered inward — pre-set). WILL: "Michael." No answer. Two steps in (scripted): smoke, terror-stink grading (desat + warm rot tones), and low in the frame — Michael bent over Sarah, Tommy crouched beside him with the same hunger — **silhouette and shoulder motion only; feeding is audio + shape, never detail; Tommy is 6 — absolute restraint.** Neither looks up. VO 170.01: "They were too busy feeding." Scripted back-out; heel catches the broken threshold; recover; run. Event: CE_C01_MICHAELS_HOUSE; on exit → Mutation.AdvanceTo(Infected_Stage1) + VO 175.01 (fingers numb first; then toes — "The virus was moving through him. Taking ground.").

## CS_HY_C01_090 — The Fall and the Heel (BEATS 0300–0310; P0186..P0203) — A: 0:25 · B: 0:30
**Part A (trigger: sidewalk-crack volume):** foot catches; Grace flies; elbow opens bright against the gray; her scream slices through the sirens. Three houses down, figures turn in unison — five, six — a woman in a blood-soaked nightshirt shrieks and breaks into a run. The hunt cry answers from the dark. Events: CE_C01_GRACE_ELBOW; spawn scripted infected; Mutation.AdvanceTo(Infected_Stage2). **Control returns in crawl state** (objective marker: Grace, 6 m).
**Part B (trigger: reach Grace | fail: stall >20 s → death/reload):** the woman leaps — shadow stretched across the streetlight, mouth open, reaching — Grace looks up — VO/text-free; **"Protect her"** rendered as two-frame black-screen title (the manuscript's command word, ADL note: subtitle row 000.PB "Protect her." as internal caption). Will launches off the ground; bare heel into the side of her head; the crack splits the air; she hits the asphalt and twitches. He sweeps Grace up one-armed, snatches the tiger off the concrete, presses it back into her hands (ScriptedTigerTransfer(true)), and runs. Events: CE_C01_FIRST_KILL_DEFENSE; timer pin 48:33 (2913 s); SAVE_C01_STREETS on sequence end.

## CS_C01_030 — "The Edge" (BEATS 0320–0350; P0204..P0245) — 3:10 · WILL_INACTIVE (no hybrid: zero player agency from first frame)
Location SUB_C01_Edge (streets give out into open fields; colony burning behind; festival lights turning through smoke).
- **S010 (0:00–0:35):** Arrival exhale: Will lurches to a stop; sets Grace down; doubles; vomits bile. Grace, soot-streaked, tiger in fist: **GRACE: "Daddy? Daddy, are you okay?"** He tries to answer; his tongue won't shape words. Phone insert: **44:51** (timer pin event; HUD hidden after this — the phone is the last read). VO 180.01–02: "Twelve minutes. Barely twelve minutes since her teeth found my arm. The turn comes between forty and fifty. Always. Every clinic broadcast." / "Something in me was burning hotter than the rules allowed."
- **S020 (0:35–1:10):** The crest. Subjective camera: vision fractures (chromatic split, smoke/dirt/Grace's-face shards); he screams (full-body, distance-miked — grief and biology in one sound). Sensory FX: the pulse in her throat rendered as low-frequency visual throb; the elbow smear glows warm in his perception (Hound-precursor grading). VO 180.03: "I smelled her blood. Her fear. And under both, something warm. Living. Terrible." The craving wipes the world clean (audio drops to heartbeat + white).
- **S030 (1:10–2:10):** The near-attack — staged exactly, never interactive: he shoves her; she falls, eyes wide with betrayal; the snarl (not a man's sound); the lunge; her ankle caught, dragged back; teeth snapping on air; her heel into his nose — vanishing under the craving; pinned into the dirt, hands on her small shoulders; his mouth opens; her pulse in frame.
> GRACE *(voice breaking clean in half)*: "No, Daddy. Please don't hurt me."
- **His teeth stop an inch from her throat.** Hold. Spit-flecked snarl; shaking hands; the one part of him that will not — will not — let go (VO-less; performance carries it).
- **S040 (2:10–2:45):** The arm. Under the acid-burn, a clean impossible warmth: torn flesh draws tight; tissue knits; skin seals; the blood slows, and stops (macro insert — the game's first mutation image). Event: Mutation.AdvanceTo(Immortal_Onset) + CE_C01_IMMORTAL_ONSET. He doesn't understand it; he's drowning in red: he snaps at her face, misses by inches —
- **S050 (2:45–3:10):** **Darkness takes him mid-lunge.** Hard black on the lunge apex (no impact). Two seconds of silence. Grace's breathing, alone, in the dark. Events: CE_C01_EDGE_REACHED, CE_C01_NEAR_ATTACK; StopInfectionTimer; travel → MAP_C01_SyndicateOffice.
- **Framing laws:** no gameplay camera, no pause access (T-C01-019), Grace's peril framed on faces and hands, never leering; the stop is the point — the cut never implies the bite landed.

## CS_C01_040 — "Mr. Syndicate" (BEAT 0360; P0246..P0259) — 1:30
Location MAP_C01_SyndicateOffice. Marcus staged per identity locks: expensive dark suit, executive stillness, **face never fully resolved** — silhouette against the window, reflections that "give back almost nothing," over-shoulder and hands-on-glass coverage only.
> SYNDICATE CALLER (phone, filtered): "Yes, sir, Mr. Syndicate. The New Bakersfield deployment is proceeding within parameters."
- Wide: the man at the window, far east, high above the dead glitter of the old world; an orange glow staining the horizon.
> CALLER: "Eighty percent saturation within six hours. Bleeder colonies along the western coast will be disrupted. Supply lines are breaking. Panic migration has begun."
- He listens without moving. Beyond the glass, the coast burns.
> MARCUS *(quiet enough to sound procedural)*: "Good. Move the collection teams to the interior line."
> CALLER: "Yes, sir."
- He ends the call. Stays at the window, fire spreading across the glass. Then — the smile (jaw/cheek in silhouette only).
> MARCUS: "I'll find it. No matter what it takes."
- Events: CE_C01_SYNDICATE_REVEAL; **guard verified: SYN_KNOWS_WILL remains false** (he is hunting an *it* — an anomaly class, not a name; canon §3.3.10). End card "CHAPTER 2 — THE DOPPELGANGER" → SAVE_C01_END (boundary) → Batch 2 handoff.

### Sequencer implementation checklist (applies to every sequence above)
1. Create Level Sequence at the stated path; frame rate 24 fps display / 0.01 s tick resolution.
2. Camera Cuts track + one CineCameraActor per shot (focal lengths as scripted; f/2.8 default; manual focus pulls where inserts specified).
3. Possessables for placed proxies; Spawnables for one-scene actors (frenzied woman, infected group).
4. Audio tracks per AUD-* IDs; subtitle timing authored in `DT_Subtitles_C01` and driven by the dialogue runner bound to sequence markers.
5. Event track rows exactly as tabled (names must match CanonState flag names — validation test compares).
6. Playback settings: DisableMovementInput/DisableLookAtInput/HideHud = true (also enforced controller-side — double lock).
7. `REQUIRES_VERSION_VERIFICATION`: exact menu names for Event Track endpoint binding in the installed 5.4.x hotfix; verify against Sequencer docs on engine arrival.
