# Chapter 2 Cutscene & Hybrid-Sequence Scripts — "The Doppelganger"

## How This Component Fits the Overall Game Build
These sequences carry the entire inner war: the four temptations (relief, grief, power, abandonment) whose refusals are canonical outcomes and therefore can never be player inputs, the doppelganger's standing threat ("I only need one"), the three-second wake, and the reflection motif that returns in C23. They are played by `UWillCutsceneSubsystem` from `DT_Scenes_C02` triggers, lock input at the exact canonical moments, and hand control back only per the beat map. Downstream: CS_C23's Immortal strip reuses this antagonist, this voice treatment, and the mindscape kit built here. Failure appears as any refusal reachable or avoidable by input, the mirror fight winnable, or the wake granting control early. Validation: T-C02-002…014.

Common header values: sequences live under `/Game/Willpower/Cinematics/Chapter02/`; 24 fps display; input lock = CutsceneLocked (double-enforced); skip profile-gated after first completion; saves boundary-only (SAVE_C02_MINDSCAPE / SAVE_C02_END); subtitles `DT_Subtitles_C02`; dialogue manuscript-verbatim; the doppelganger's voice = Will's actor, tripled layers a half-beat out of sync ("three Wills down a drainpipe" — MetaSound patch `MS_Doppel_Voice`).

---
## CS_C02_010 — "They Were Never Real" (BEAT-C02-0030; SRC-C02-P0010..P0018)
Trigger: center-street volume in GS_C02_010. Duration 1:10. Location MAP_C02_Mindscape / DL_C02_Street.
- **S010 (0:00–0:15):** The voice from behind — layered. Will turns (scripted 180° with camera whip that overshoots 10° and settles — dream physics).
- **S020 (0:15–0:45):** The reveal, 50 mm push: his face, his stance, weight on the balls of the feet. Then the wrongness in order: eyes (lid-to-lid black, zero reflection — material `M_Doppel_Eyes` absorbs all specular), ash skin with veins that MOVE (panner-driven subdermal worm layer), the grin too wide, broken-porcelain teeth.
> DOPPELGANGER: "They were never real." *(over S010 — answering the hands inspect)* / "You're dead, Will." *(street echo event: "Dead, Will. Dead, Will. Dead." — delay taps down the corridor)* / "The man you were. The husband. The father. The champion. All of it. Gone." *(head tilt)* "There's only hunger now. Let me show you."
- **S030 (0:45–1:10):** Will swings without answer — match cut into HY_C02_010 combat idle mid-punch (the first swing is the cutscene's last frame and the fight's first input frame).
Event tracks: CE_C02_DOPPEL_MET (0:20). Audio: AUD-C02-003 street-breath bed, 004 voice patch, 005 echo taps.

## CS_HY_C02_010 — Mirror-fight stingers (BEAT-C02-0040; P0019..P0026)
Interleaved inserts inside HY_C02_010 combat (each ≤6 s, input-locked only for its duration):
- **Stinger A (strike 4):** jaw split lid-to-hinge → tissue bubbles/crawls/seals; teeth rattle back "like dice in a cup" (AUD-C02-007). > DOPPELGANGER: "You can't kill what heals faster than you can hurt it."
- **Stinger B (strike 8):** brow split, skin stitches before the blood lands; the intimate laugh. > DOPPELGANGER *(quiet)*: "You can't win. I'm you. I know every move."
- **Mirror rules run in gameplay between stingers (DT_C02_MirrorRules); the Brazilian-ender combo is special-cased: it eats the jab-cross, lets the hook carve its cheek, leans in as it knits.**

## CS_C02_020 — The Clinch (BEAT-C02-0050; P0027..P0033) — 0:40
Trigger: knee input ≥45 s (or auto 90 s). The knee is CAUGHT (frame-hold 2 frames); Will hangs off balance, his own black-eyed face an inch away.
> DOPPELGANGER *(whisper)*: "But I know something else. I know what you want most right now."
- Headbutt: nose bursts flat — **it does not let go** (binding: no recoil frame).
> DOPPELGANGER *(leaning closer)*: "Not victory. Not survival. Relief."
- The street vanishes: 4-frame white bloom → DL swap to DL_C02_WhiteRoom. Event: none (state carried by scene row).

## CS_C02_030 — The White Room (BEATS 0060–0080; P0034..P0051) — 2:50
Trigger: hands-inspect interact in HY_C02_020. **The relief temptation — refusal is canonical; no input exists anywhere in this sequence.**
- **S010 (0:00–0:40):** Macro inserts: pink skin, scarred knuckles restored, tendons alive. Face touch. Breath catch (actor breath, VO-less).
> DOPPELGANGER (V.O., everywhere): "I can make it stop. The agony. The hunger. The war in your skull. You don't have to keep fighting. You don't have to keep hurting. Just let me drive." *(pause — mixed soft, "a small hand finding his shoulder in the dark")* "You'll float here. You'll never know the difference."
- **S020 (0:40–1:30):** Hands open and close. The monstrous relief (grading: warmth climbs +200 K; audio floor drops to near-silence).
> WILL: "Grace."
- The light softens (exposure event).
> DOPPELGANGER (V.O.): "She'll never know. I'll be gentler than you are. I'll never scare her. I'll never pin her to the dirt with my teeth an inch from her throat. I'll never make her wonder whether her father is still inside the thing holding her hand. I'll be the perfect father, Will. Because I won't feel anything at all."
- **S030 (1:30–2:20):** The wanting — one second held long (12 s of screen time; binding: this must be allowed to be true. Framing on his shoulders dropping, not his face).
- **S040 (2:20–2:50):** The room flickers; a thin needle of real pain (single red-shift frame + acid-whisper audio). He looks at his human hands one last time. Closes them into fists. > WILL: "No." Event: CE_C02_RELIEF_REFUSED (2:45). White cracks like glass → CS_C02_040.

## CS_C02_040 — "You're Guilty" (BEAT-C02-0090; P0052..P0057) — 0:30
Purple bleeds through the seams; street slams back; Will lands on one knee, palm sinking into warm pavement (subsurface ripple decal).
> DOPPELGANGER: "Good. That was the easy one." / "You think you're noble. You're not. You're guilty."
The world flickers (DL pre-load event: DL_C02_Bedroom). Control returns into HY_C02_030 forced walk.

## CS_C02_050 — The Grief Trap (BEATS 0110–0120; P0059..P0083) — 3:30 · **framing laws binding throughout**
Trigger: bedroom volume in HY_C02_030. The false home: fan tick, blue nightlight stars, the nursery — **crib upright, whole; Leo asleep, one fist curled, blue cap snug (this is the only time Leo is ever shown clearly — because it is the lie; ADL-022: the truth stays unshown, the lie gets the light).**
- **S010 (0:00–0:50):** Nursery doorway (his hand won't cross the threshold — scripted stop). Grace's room: tiger under her arm, peaceful. Back out.
- **S020 (0:50–1:50):** The bedroom. Veronica against the pillows, reading, the stubborn strand of hair. Human. Clear-eyed.
> VERONICA: "There you are. The baby's been down an hour." / WILL *(gripping the doorframe)*: "Ronnie." / DOPPELGANGER (V.O., cold): "Don't. Don't say her name here. This isn't real. It's a grief trap."
- Page turn; the baby settles; Grace murmurs — "the ordinary music of a life that no longer existed" (audio design brief: layer these three at domestic mix levels; nothing supernatural).
> DOPPELGANGER (V.O.): "I can keep you here. Forever, if you want. Every night with her. Every morning with them. You'll never know they're gone, because you'll never wake up."
- **S030 (1:50–2:50):** Real tears (macro). > DOPPELGANGER (V.O., soft): "She'd want you to stay. You know she would. She never wanted you to suffer. Let me give you this. Let me be the husband she deserved. Let me be the father they need. You can rest." / VERONICA *(brow creasing)*: "Will?"
- The memorizing pass: her neck, the book, the thumb on the page corner, the strand of hair (four inserts, 2 s each — these exact four).
- **S040 (2:50–3:30):** He steps back. > WILL: "She wouldn't want me to abandon our daughter so I could play house with a ghost." Room dissolves to black threads (Niagara ribbon dissolve `NS_C02_GriefDissolve`). Event: CE_C02_GRIEF_REFUSED (3:20).

## CS_C02_060 / CS_HY_C02_040 — Horde & the Fall (BEAT-C02-0130; P0085..P0089)
Street returns dying; the faceless horde waits. Combat HY_C02_040 runs (free kills, dream bodies). At 8 kills / 60 s: two grapplers attach (scripted) → driven through a storefront window that never existed → glass liquefies → water → teeth → screaming fans (0:20 transition sequence, all-Niagara morph) → canvas impact.

## CS_C02_070 — The Arena / Power (BEATS 0140–0160; P0090..P0114) — 3:20
The octagon: 20,000 voices, chain-link trembling. **The power temptation.**
> DOPPELGANGER: "You were a fighter before you were anything else. Before the husband, the father, the killer. You solved every problem with your body because your body was the only thing you ever trusted." *(arms spread; cage expands)* "Let me give you something your body still remembers how to want. Power."
- The flood (S020): senses detonate — every heartbeat as invitation (heartbeat-sonar visualization pass, restrained: audio-led, 20k drums), fear-sweat/adrenaline/rot-under-dental-work scent grading. "For the first time since the bite, his body felt simple."
> DOPPELGANGER: "This is what you could be. The broken thing stumbling across a dead continent — gone. The father who can't trust his own hands — gone. The man whose throat will one day fail before he can say I love you — gone." *(crowd chant: "Will Power — Will Power —")* "No one touches her again. Not a guard. Not a wall. Not anything that comes out of the dark for her. Isn't that all you ever wanted? Enough that the world finally shuts up? You could be the wall between her and every hungry thing the dark still has left."
- S030 the hands: gray now, thickened, near-claws — **but still his**: the four memories as 1.5 s inserts (teaching the jab at three; the fever forehead; carrying her in asleep; the shove into the dirt). The almost— cut off (hard black 2 frames).
> WILL *(closing them)*: "Power isn't the problem. It's what power costs." / *(the lights hum; the smile thins)* / WILL: "And I already know what you charge."
- Arena collapse: canvas splits, cage tears, crowd hauled into the bruised sky in strips (audio stretch). Event: CE_C02_POWER_REFUSED (3:05).

## CS_C02_080 — The Truth: The Road (BEATS 0170–0180; P0115..P0135) — 2:40
Cracked highway, morning-clean light (deliberately the chapter's only clean daylight). Older Grace (10–12, longer hair — aged proxy CHR_Grace_Older, used only here) walks with a clean-skinned stranger, fingers laced, and laughs — **a real laugh (casting/direction note: this laugh is the weapon; it must be genuinely bright).**
> DOPPELGANGER: "He found her at a checkpoint. After you left her. Because eventually you understood what I've been telling you. She's safer without you." / "Every day you stay, you put her in danger. Every settlement you enter, you poison. Every person who helps you pays for it. The last gift you can give her is your absence."
- The offer: "I can make sure she reaches a wall that holds…" (full verbatim run P0128–P0130, delivered over the walking two-shot). The dark alternatives (P0132: put down at a wall / caving to the hunger / run down by the turned) — rendered as three 1 s grade-shifted flash frames, no literal staging.
> DOPPELGANGER: "Those are your paths, Will. One of them ends with her whole. It isn't the one where you're holding her hand."

## CS_C02_090 — The Answer (BEATS 0180–0190; P0136..P0156) — 2:30
- Insert: Grace in the dirt (tonight's real memory — 1 s, desaturated). "Please don't hurt me." (subtitle only, no re-voiced line — memory text).
> WILL: "You're right." *(the doppelganger blinks — first surprise)* "She'd be safer without me. Any child's safer without a monster for a father. Any wall's safer without me at its gate. But safer isn't the same as loved."
> WILL *(low)*: "She'd be alive somewhere with a stranger who found her at a fence. A man who'd hand her to the next patrol the day the food ran short." / "You keep saying safe. You mean far from me. They're not the same thing." / "Nobody out there bleeds for her the way I will. They'll keep her until it's hard. Then they'll keep themselves." / *(rougher)* "Love is what's left when staying costs something. That's the only thing standing between her and the dark that doesn't quit halfway."
> WILL: "I've failed her every way that counts. I couldn't save her mother. I couldn't save Leo. I couldn't keep my own hands off her tonight. But I can be the one who doesn't leave. And I'm the only one who'll go dry to keep her breathing — even when my hand's the wrong shape, even when the craving's louder than my heart, even when I have to claw back from whatever you are to do it."
- The step closer; the doppelganger's small retreat (binding: it moves back first). > WILL: "I can stay. That's the one thing you can't do."
> DOPPELGANGER: "You'd keep her in the fire and call it protection." / WILL *(not turning toward the laughing girl)*: "I'm choosing her. The world's on fire. I'm choosing to make sure she never gets burned by it. I'd carry her through and burn in her place." / "Every night. Until I can't. And then I'll have taught her how to keep herself."
- Sky cracks; highway splits over black static; the false morning tears away. Event: CE_C02_ABANDON_REFUSED (2:20).

## CS_C02_110 — The Standing Threat & Shatter (BEATS 0210–0220; P0157..P0171) — 1:20
The street dying for real: pavement exhales and stops, buildings sag, sky in jagged seams.
> DOPPELGANGER: "This isn't over." / WILL: "I know." / "I'll be back every time you weaken." / "I know." / "Every time you doubt." / "I know." / *(leaning in, teeth catching purple)* "You can win tonight. You can win a hundred nights. But I only need one." / WILL *(fists curling)*: "Then come back tomorrow."
- Event: CE_C02_DOPPEL_STANDING_THREAT (1:00). The world shatters on **GRACE (real, piercing): "DADDY!"** — Will's spinning back fist hits nothing; everything tears like wet paper. Hard cut.

## CS_C02_120 — Three Seconds (BEATS 0230; P0173..P0182) — 1:30
MAP_C01_NewBakersfield edge, exactly where CS_C01_030 ended: Will over Grace, hands on her shoulders, her scream still leaving her throat. Title-less time reveal via VO subtitles: "Thirty minutes in the dream. Three seconds in the world." (rows 120.01–02).
- The throw-away: he hurls himself sideways, scrambles back on hands and heels, gravel tearing palms. Stares at his hands. > WILL *(voice breaking like dry wood)*: "Grace."
- She lies curled, sobbing. VO 120.03: "She didn't know what he had fought. She only knew what he had almost done." (first-person delivery: "She didn't see any of it. She only saw what I almost did.") Events: CE_C02_WAKE_3SEC (0:20). Exit: control returns in CRAWL state → HY_C02_050.

## CS_HY_C02_050 — The Embrace (BEATS 0240–0250; P0183..P0202) — 1:50
Trigger: reaching Grace in HY_C02_050 crawl.
> WILL: "I'm sorry. Baby, I'm sorry. I'm here. It's me. It's Daddy." *(the reach, then the stop — hands trembling in the air; permission asked)*
- One terrible second she doesn't move. **Then she lunges into his arms** (she moves first — binding). Rigid, then folding; he holds still and lets her cling. Her eye-reading pass: his eyes with black threads, something moving behind them — she checks each piece against the father in her head, finds enough, presses back into his neck.
- The pain arrives (S030): spine arch, jaw creak, VO 130.01 (the it-became-the-world passage, first-person condensed). The healed forearm insert: four punctures gone, proof gone. Event: CE_C02_GRACE_EMBRACE + CE_C02_BITE_ERASED. Exit: stand-with-Grace scripted lift → control returns carrying her (HY_C02_060).

## CS_HY_C02_060 — The Reflection (BEAT-C02-0260; P0203..P0212) — 0:20 (2.5 s lock core)
Trigger: darkened-car pinch on the walk out. His reflection in the ash-smeared glass: **the doppelganger — fully black eyes, jagged grin — for one heartbeat (12 frames), then his own face** on the hard blink. VO 140.01: "Or close enough to fool a casual glance." Walk-out VO over the last meters: "He'd won tonight. He already knew what that bought him. The chance to do it again tomorrow." (first-person: "I won tonight. I know what that buys me. The chance to do it again tomorrow.") Events: CE_C02_REFLECTION_SEEN; SAVE_C02_END on edge trigger → Chapter 3 card.

### Sequencer implementation checklist
Identical to the Chapter 1 checklist (`..\..\01_Batch_01_Prelude_Chapter_01\Cinematics\Chapter_01_Cutscene_Scripts.md` §end): Level Sequence per ID at the stated path, Camera Cuts + CineCamera per shot, possessables for Will/Grace proxies, spawnables for the doppelganger/Veronica-false/older-Grace/stranger (one-scene actors), audio per AUD-C02-*, subtitle rows in `DT_Subtitles_C02`, event-track names matching CanonState flags exactly, playback locks double-enforced. `REQUIRES_VERSION_VERIFICATION`: Niagara ribbon-dissolve GPU sim feature set against the pinned 5.4.x on engine arrival.
