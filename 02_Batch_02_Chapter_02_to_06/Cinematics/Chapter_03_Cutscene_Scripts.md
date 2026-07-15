# Chapter 3 Cutscene Scripts — "The Syndicate's Web"

## How This Component Fits the Overall Game Build
Chapter 3 is pure scripted cinema (16/16 beats WILL_INACTIVE_CUTSCENE): the player's education in the Syndicate as system. It pays off C01's gray windbreaker, introduces Reginald Vance and Mira Chen (voice), names Tao in Reginald's private thought, and plants the gold pin. All five sequences chain inside `LS_C03_Master`; the chapter has no control anywhere. Failure appears as a resolved Marcus face, a convinced Mira, or missing pin/flag events. Validation: T-C03-001…007.

Common header: `/Game/Willpower/Cinematics/Chapter03/`; Marcus face-lock law binding in every shot (silhouette/rim/hands/over-shoulder; reflections "give back almost nothing"); Reginald front-lit by design contrast; Mira is VO + phone-screen name card only (ADL-014); subtitles `DT_Subtitles_C03`; dialogue manuscript-verbatim.

---
## CS_C03_010 — "The Web" doctrine montage (BEATS 0010–0020; SRC-C03-P0001..P0010) — 1:40
Cold open on the four media plates (MED-C03-001..004, emissive-plane treatment): shortage riot board, rerouted convoy map, gate guard waving the wrong truck, silent radio after a colony's last call. VO-less; score "web theme" only. Then the office: amber city forty floors down, Marcus at the glass, "a face the glass declined to give back whole."
> Narration is carried by the plates + one subtitle-free hold; the manuscript's thesis line lands as MARCUS (V.O., interior — the game's only Marcus V.O., ADL-023, justified as the doctrine montage's authorial frame): "A wall is only a wall until someone controls the gate."
Event: chapter title card "CHAPTER 3 — THE SYNDICATE'S WEB" at 0:05.

## CS_C03_020 — Reginald (BEATS 0030–0060; P0011..P0050) — 4:30
The door; "You're late." / "Traffic above the quarantine line. You know how the patrols are." / "I know how everything is." Only then does he turn (rim only).
- The four dead colonies extinguish on the screens in order: New Monterey, Salinas Refuge, Del Rey, New Bakersfield (screen-media events, each with a soft data chirp — inventory, not elegy).
- Mira setup: "She's fishing." / "She's measuring the depth before she steps in." Full verbatim run through the New Albany doctrine ("A city doesn't need to belong to me to serve me…") and the windbreaker payoff:
> MARCUS: "No one watched the handles of the children's rides, the counters at the festival booths, the gloves of one forgettable man in a gray windbreaker."
- The Miles crack: Reginald's "But since Miles—" — Marcus's deliberate stillness (direction: the tightening under the jacket, the half-second-late breath; camera does NOT move — the actor produces the millimeters). "Report," closing the subject "like a hand over a flame."
Events: CE_C03_VECTOR_CONFIRMED (windbreaker line), CE_C03_MILES_NAMED (the stillness beat).

## CS_C03_030 — "Stopped Himself" (BEATS 0070–0090; P0051..P0076) — 3:10
Reginald's report (interior line, captives, flagged candidates) → the New Bakersfield note:
> REGINALD: "…Except the man got his teeth to the girl's throat and stopped himself. Then he picked her up and ran through a collapsing block before the team could move."
- The glass pauses half an inch off the wood (macro insert — the chapter's biggest camera event is a glass not making a sound).
> MARCUS: "Stopped himself." / "If infection can be governed, the market is a habit, not a law…" *(full verbatim)* / REGINALD: "Then he's a threat. Not an asset." / MARCUS: "He's both. Which is precisely why no one else touches him." / "Find him." *(the quiet-relay instructions verbatim, ending)* "…and no nervous collection lead deciding what a thing like this is worth." / "And if he was right, I've found the only thing in this hemisphere worth more than every colony I've burned."
Events: CE_C03_STOPPED_HIMSELF_REPORT, CE_C03_FIND_HIM_ORDER.

## CS_C03_040 — Mira's Call (BEATS 0100–0130; P0077..P0121) — 4:50
The phone buzz pulls the room tight; Reginald's transformation at the window (posture warm-up — one unbroken 40 mm shot as the performance assembles). Phone-screen insert: MIRA CHEN — NEW ALBANY — ENCRYPTED RELAY.
- The call, complete and verbatim: wheat blight / "I don't care about wheat blight." / the four colonies ("Someone is cutting tendons instead of stabbing the heart.") / "Don't." / the manifests ("Clean labels. Rotten timing… The geography is damning.") / **Reginald's private Tao beat: 1.2 s insert on his eyes over the phone + whisper-VO "Tao." only (internal narration not spoken, §6.6)** / "a slaughterhouse with rules" / the audit promise ("And I'll bury it.") / "Your word is why I'm calling instead of mobilizing my militia." / the hook-inside-the-offer pause / "See that you do."
- Marcus listens "to the seams" (cutaways: the amber turning in the glass; craftsman's mouth-shift at her diagnosis).
- Line dies; the performance drains out of Reginald in reverse order (warmth, mouth, eyes — direction note).
> MARCUS: "Well performed. She believes you?" / REGINALD: "She believes I'm lying. She's sharp. She'll prove it eventually." / MARCUS: "…She won't trace it to this floor, because there is no thread between her and this floor that I have not already cut. Let her have you, Reginald, if it ever comes to that. You're expensive. You're not irreplaceable."
Events: CE_C03_TAO_SEEDED (insert), Mira-unconvinced canon guard (T-C03-004: no line, camera, or subtitle may imply she accepted the explanation).

## CS_C03_050 — The Gold Pin (BEATS 0140–0160; P0122..P0144) — 2:20
The physical map wall (`SM_SynMapWall`) — no screen, no digital trail. Red pins: New Monterey, Salinas Refuge, Del Rey, New Bakersfield ("wound and market at once").
- Next deployments verbatim (Santa Maria, Oceanside, interior corridor) — "The instructions came without hesitation."
- The pin: not red. **Gold.** Pressed over New Bakersfield (animated pin rig, macro — the game's most important prop insert to date; 3 s hold).
> MARCUS: "Last seen here. Walking out while the block came down behind him." / "Find where the anomaly went. Observe first. Take him alive, whatever it costs. His heart stays beating, or we lose the strain he carries." / REGINALD/MARCUS: "Alive." / "Alive." / MARCUS: "The flesh market requires inventory. But first, it requires understanding. I taught the world how to break. I'd like to know how this one learned not to."
- Closing wides: "Once the web felt you, it did not chase. It only tightened." (subtitle-free; the line is rendered as the final camera move — a slow, symmetrical tightening push on the gold pin).
Events: CE_C03_GOLD_PIN (pin placement), CE_C03_ALIVE_ORDER; **guard: SYN_KNOWS_WILL stays false** (no name exists in this chapter — the C05 recognition flips it); SAVE_C03_END → "CHAPTER 4 — THE ROAD".

### Sequencer implementation checklist
Per the Chapter 1 checklist. Additional: media plates as MediaTexture planes with baked plate videos (external production dependency MED-C03-001..004 — specs in Batch_Asset_Manifest); pin rig is a skeletal micro-asset (`SK_Pin_Gold`) with a single placement montage; Marcus face-lock verified by T-C03-003 camera audit (every cut listed against the lock rule).
