# Chapter 4 Cutscene & Hybrid-Sequence Scripts — "The Road"

## How This Component Fits the Overall Game Build
These sequences carry C04's non-mutable spine: the Mommy truth, the near-feed check, the family drawing, the shark story, the turtle mercy, the entire Arthur meeting, the strain naming, the Feeder-fight finishers and escape, the sensation-loss reveal, and the watch pact. Arthur's scenes establish the performance grammar (blade discipline, doctor's eyes, dry humor as armor) every later Arthur scene inherits through C23. Failure appears as any finisher player-ownable, the squirrel feed completing, or Arthur's blade leaving him. Validation: T-C04-002…017.

Common header: `/Game/Willpower/Cinematics/Chapter04/`; locks/skip/save rules per Batch 1 policy; subtitles `DT_Subtitles_C04`; dialogue manuscript-verbatim; night scenes moon-keyed (no fill romance — the road is hard).

---
## CS_C04_010 — "No, Baby" (BEAT-C04-0020; SRC-C04-P0010..P0019) — 1:20
Trigger: 400 m walk volume in GS_C04_010. Carry two-shot, slow push.
> GRACE: "Daddy?" / WILL: "I'm here." / GRACE: "Is Mommy coming?"
- The road tilts (camera: 2° dutch drift + step falter). VO 010.01 (locked-door simile, first-person condensed: "She asked it the way a kid checks a locked door twice. In case the world changed its mind."). VO 010.02: "Last night I killed my wife with a table leg and kept moving, because Grace still breathed."
> WILL *(into the dark ahead)*: "No, baby."
- She goes still; then presses her face into his neck; the tears come through hot (audio: cloth-muffled breathing only, no score). VO 010.03: "Each step took a little more of the man she still needed to recognize." Event: CE_C04_MOMMY_TRUTH. Exit: control returns mid-stride.

## CS_HY_C04_030 — First Free-Hand Kill finisher (BEAT-C04-0060; P0041..P0047) — 0:20
Trigger: third strike lands in HY_C04_030. Single unbroken 35 mm: jab snaps the head, second splits the lip, the cross through the jaw with full hip turn ("thrown by the man he'd been, powered by the thing he was becoming" — VO-less; the animation carries it); down before the twitch finishes — hands to head and chin, twist, crack, nothing. Half a second of silence (binding hold). Then the answering screams. Event: CE_C04_FIRST_FREEHAND_KILL. Exit: control in scoop-and-run.

## CS_C04_020 — The Basin (BEAT-C04-0080; P0053..P0059) — 1:10
Time-compression montage (night→dawn→desert day, three dissolves) into the overlook: the too-still fortified town, threads of smoke, colorless sky. Grace against the rock — day handing her back her age (framing note: coat swallowing the shark pajamas, tiger crushed two-armed).
> WILL *(voice scraped to a thread)*: "We go wide around this one." / GRACE: "Is it bad?" / WILL: "I don't know."
VO 020.01: "The world had taught her what 'I don't know' meant." Then the rest-negotiation verbatim: "We wait for dark to move." / "You can rest." / "What if you leave?" / "I won't go far." *(her eyes open — not the same answer)* / "I'll be close enough to hear you." Event: CE_C04_TOWN_BYPASSED. Exit: control at camp (GS_C04_040 forage).

## CS_C04_025 — The Near-Feed (BEATS 0100–0110; P0068..P0082) — 1:40
Trigger: squirrel-catch volume in the hunt loop. **The squirrel goes from leap to fist before he chooses to move** (8-frame catch, camera late to the action — the body outrunning the man).
- Claw lines open AND close on his skin (macro); heart racing under his fingers; "Not pity. Not disgust. Recognition." (VO 025.01). Mouth floods; the raise — coarse fur brushing his lips —
> GRACE (O.S.): "Daddy?"
- Freeze. The jaw forced open one muscle at a time (direction: this is the fight of the scene; 6 s of screen time on a jaw).
> WILL: "I'm here, baby." / GRACE: "You were gone." / "I'm here." / *(her eyes on his fist)* "Are we eating that?" / WILL *(the laugh that never makes it up)*: "Yes." / GRACE: "Okay."
- Quick-kill insert (hands, not teeth — off-frame, sound only). Event: CE_C04_NEARFEED_CHECKED. Exit: camp vignette (fire build scripted background).

## CS_HY_C04_050 — The Family Drawing (BEAT-C04-0120; P0083..P0093) — 1:30
Trigger: stick interact at the fire. His hand draws on its own: tall figure, medium, small — then one more, barely a line and a dot (top-down insert; firelight).
- The stick snaps. Then the tearing: the smallest figure gouged first, then Veronica, dirt jumping, until the family is torn ground (hand-cam energy, 3 cuts, no music).
> GRACE *(very small)*: "Daddy?" / *(he stops; the splinter pushes itself back out of his palm — macro, grief-ejection image)* / GRACE: "Are you okay?" / WILL: "I'm okay, baby."
VO 050.01: "She didn't believe me. She was too tired to argue." Event: CE_C04_FAMILY_DRAWING. Exit: he feeds the broken stick to the fire → "Want a story?" interact arms CS_C04_030.

## CS_C04_030 — The Daddy Shark (BEAT-C04-0130; P0094..P0112) — 3:40
The chapter's held breath; one slow ring of shots around the buried fire. Complete verbatim story, played against her falling asleep:
> WILL: "Once, there was a daddy shark and a baby shark. They lived in deep water, where the light was green and everything was safe. The baby shark was little. But brave." / "One day hunters came. They threw their nets and took the baby shark away." / "The daddy shark chased them as far as the sea would let him. But the hunters went up onto land, and sharks can't walk on land. So the daddy shark went to a sea witch." / "The witch gave him legs. But everything has a price. Every step hurt. The air burned his gills. The sun dried him out. And the hunger on land was a different hunger. Crueler. Never full." / "The daddy shark didn't care. His baby was on land, so land was where he went. He fought the hunters, and every fight cost him a tooth. He killed and bled and kept walking, because the baby shark was waiting." / "By the time his last tooth was gone, he reached the place where they kept her. He carried her back to the sea. The water took her, and she swam, and she was free."
- She's asleep. He finishes anyway, quieter (mix drops to fire-tick + voice):
> WILL: "Before he could change back, the hunters caught the daddy shark on the shore. No teeth left. No claws. No way to fight. They killed him there on the sand. But he was still under the sea witch's spell, so he didn't bleed. His life went into the ocean instead. Into the currents. Into every wave." / "The daddy shark died smiling, because his baby was safe in the water. And even though he wasn't a shark anymore, he was part of the sea now. He'd always be with her. In every current. Forever."
Event: CE_C04_SHARK_STORY (this story is the C28 ending's emotional key — ledger cross-reference locked). Exit: fade to night hunt (GS_C04_050).

## CS_C04_040 — The Turtle (BEAT-C04-0150; P0119..P0130) — 1:30
Trigger: post-flip, Grace's approach. The cracked shell catching moonlight; the turtle favoring one side.
> GRACE: "It has a crack. See?" / WILL: "It'll heal. Turtle shells grow back." / *(she looks at his forearm — four pale lines nearly gone; her finger close, not touching)* / GRACE: "Everything heals on you now. But it still hurts. Doesn't it?"
- VO 040.01: "She wasn't asking whether I needed a bandage. She was asking whether the healing made the hurting stop. And she already knew." The turtle vanishes under a bush.
> WILL: "Yes."
- She nods "like he'd only confirmed something she'd been carrying a while," turns back to the pit. Event: CE_C04_TURTLE_MERCY. Exit: follow her (squirrels in hand) → scent trigger arms HY_C04_060.

## CS_C04_050 — "Get Away From Her" (BEATS 0160–0200; P0131..P0198) — 5:10 · four shot groups
Trigger: 12 m sight of the kneeling stranger. **The game's most important character introduction; every blocking note is from the manuscript and binding.**
- **G1 The Standoff (0:00–1:20):** Arthur at Grace's wrist, doctor's ease; kukri on the belt. > WILL *(low, broken)*: "Get away from her." — Arthur turns fast, and steps OVER Grace. Between. Hand to the blade. > ARTHUR: "She is only a child, you monster." — the word kicking the hunger's door (red-shift pulse); the survivor's crouch; the snarl "from caves and slaughter floors." > ARTHUR: "Listen to me. I don't want to hurt you." *(the wrong sentence lands; he corrects)* "I will hurt you. If you come any closer to her." — the fighter's read (VO 050.02: blade right, left foot forward, weight too far back — "The infected part of me liked the math.") > ARTHUR *(stripped to bone)*: "Please. Let me take her to New Albany. I'll find you five times her weight in less innocent people." — Will stops cold.
- **G2 The Recalculation (1:20–2:20):** > WILL: "This is my daughter." — confusion, doubt, hard recalculation across Arthur's face (single 85 mm hold). > WILL: "I'm already taking her to New Albany." / ARTHUR: "What the hell are you?" / "Your eyes say you were infected recently. How long?" / WILL: "Last night." / ARTHUR: "Bullshit. The virus turns you inside an hour of direct exposure." / WILL *(past the edge, to her sleeping face)*: "I won't." / "I can't let it. Not until she's safe." — the wash goes quiet; "Will only looked at her. Not like prey. Like gravity." (binding frame: his eye-line drops to Grace on the line; the grip eases a fraction).
- **G3 Grace Wakes (2:20–3:50):** the dream-turn sound; her eyes opening onto boots → legs → blade → father. > GRACE: "Daddy?" *(his head turns so sharply the man flinches; the snarl dies)* "Daddy, who is that?" — the word reaching the stranger (insert: the blade lowering one inch — "Only an inch. Will saw it."). > GRACE *(seeing the blade, knees in)*: "Is he bad?" / WILL: "I don't know yet." / ARTHUR: "Fair." *(steps off her blanket)* "I was checking her pulse. She looked half-starved. Dehydrated. I thought she was out here alone." / WILL: "She's not." / ARTHUR: "No. I can see that now."
- **G4 The Canteen (3:50–5:10):** > GRACE: "Daddy, I'm cold." — Will's reflex; the blade jumps; three-way freeze. > GRACE *(quiet)*: "He won't hurt me." / ARTHUR: "You sure about that, sweetheart?" *(her chin trembles; she nods)* — the slow crouch, palm open, "choosing touch over speed"; Arthur seeing the flicker, the control, the cost (his blade down another inch). > ARTHUR *(dry)*: "Well. I reckon if you haven't eaten her yet, you aren't too likely to start with me." / *(gentler)* "Name's Arthur. Arthur Hawks." / GRACE: "Are you a doctor?" / ARTHUR: "I was." / WILL: "She needs water." / ARTHUR *(canteen out — to Grace, not Will)*: "Small sips."
Events: CE_C04_ARTHUR_MET (G2), Arthur registered NamedTarget-invulnerable from first frame. Exit: chains into CS_C04_060.

## CS_C04_060 — "Willpower" (BEAT-C04-0210; P0199..P0210) — 1:20
> ARTHUR *(doctor's eyes sharpening)*: "William Power?" *(Will goes still)* "As in Willpower. Six-time middleweight champion." / "I sat front row for your Vegas fight against Kamaru 'The Nigerian Nightmare' Usman. You were something." / WILL *(down at her hand in his shirt)*: "That was a long time ago." / ARTHUR: "The way you countered that takedown in the third — I was on my feet the whole round." / WILL: "I'm not that man anymore." / ARTHUR *(the survey: ashen skin, shadowed eyes, closed wounds, the clinging child — then quiet)*: "No. I suppose not."
Event: CE_C04_ARTHUR_RECOGNIZED. Exit: sundown travel leg (GS_C04_060).

## CS_C04_070 — The Accords (BEATS 0230–0240; P0217..P0240) — 3:30
Rock-cluster sit (she needed to sit and wouldn't say so — blocking note). Complete verbatim lore scene: "You know how the world works now, sweetheart? The Accords?" → Free Flesh Accords, Feeders/Bleeders ("Because they bleed?" / "Because they bleed."), "A deal?" / "A ceasefire. Between people still deciding whether to kill each other." → Roamers ("Hunger with nothing holding the leash.") → the Flagstaff colleague (two nurses by noon, the children's ward by dark, "and I was the one who had to put him down") → **"The Accords don't stop what we are. They just give us rules for hiding it."** — Will hears the *we* (insert: Will's eye flick; no line).
- The clinical turn: healing "almost unheard of"; the Weaver read ("Nervous system rewiring ahead of thought."); > WILL: "Which one am I?" / ARTHUR *(long look)*: "Maybe both." — the infection rolling "as if it liked being named" (subtle skin-crawl material pulse); Arthur's hand drifting blade-ward; Grace watching and saying nothing (three-way insert chain, no dialogue — the triangle in one look each).
Events: CE_C04_ACCORDS_LORE, CE_C04_STRAIN_NAMED. Exit: ridge spawn arms HY_C04_070.

## CS_HY_C04_070 — Three Feeders (BEATS 0250–0260; P0241..P0258) — inserts + finishers
- **Opening insert (25 s, locked):** the three crest the ridge (scarred woman / shrieking runner / the long-armed thing hanging back, joints bending wrong); the kinship rise ("The virus heard its own language… wanted to answer it"); one foul instant — Grace as shape instead of daughter (2-frame predator-grade flash on her sleeping form — restraint: grade only, no camera leer); Will's growl — at himself; Arthur's kukri free, himself between Grace and ALL of it, Will included ("The choice landed cleanly. Will saw it. Understood it. Hated it. Accepted it." — VO 070.01 first-person). > WILL: "Stay behind the rock. Don't let them near her." / ARTHUR: "Arthur." / WILL: "Don't let anyone near her."
- **Fight (control):** runner A kill-string per impl doc; woman flank with scripted pre-thought dip insert (0.5 s), playable shin-to-knee, choke finisher locks at 15 s ("Fifteen seconds. Something in her neck gave.").
- **The escape (locked, 20 s):** the long-armed one halfway down — looks at the bodies, then Will — "a problem, not prey" (hold on its calculating face 2 s); the thin hiss; the backward scramble over the ridge "faster than a man could run." Will starts after it — **Grace whimpers in her sleep — he stops** (the whimper is the leash; audio-led). It's gone. Event: CE_C04_FEEDER_ESCAPED. Exit: chains into CS_C04_080.

## CS_C04_080 — "I Can't Feel Right" (BEAT-C04-0270; P0259..P0273) — 1:50
Split knuckles knitting while he watches (macro — bone glint, crawl, seal). Arthur out from the rock, blade still in hand; the survey (dead → hands → ridge → Grace → Will).
> ARTHUR: "Will." / WILL: "I know." / ARTHUR: "No. You don't." *(closer, "the way a man approaches a bomb that might understand tone")* "That dodge. The first one. You moved before he finished the swing." / *(Will flexing his fingers — the thin-glove-under-the-skin feeling, VO 080.01)* / ARTHUR: "What?" / WILL: "I can't feel right." / ARTHUR *(dark, quiet)*: "The more it repairs, the less human wiring's left in the path."
- Grace awake, eyes on the bodies. > WILL: "Gone. They ran." / GRACE: "One ran." / *(he has no answer; Arthur does)* / ARTHUR: "One ran. Which means we move before it brings friends."
Events: CE_C04_SENSATION_LOSS_PALMS + `Mutation.Sensation(Palms,Dulled)`. Exit: travel fade to dry-wash camp (GS_C04_070).

## CS_C04_090 — The Watch Pact (BEATS 0290–0300; P0289..P0311) — 3:50
Trigger: fire-watch sit. Across the coals, the blade laid openly over his knees ("Not hidden now. Not pretending.").
> ARTHUR: "Twenty years a physician. Then research. I've watched families tear each other apart. The virus doesn't care about love. Doesn't care about promises. Doesn't care what a person was before the urge." — the teacher patient, complete verbatim ("She never woke up. Her husband couldn't decide whether to thank me or kill me. He chose to walk away. Some nights I think he made the wrong choice.") — "That's why I don't trust myself with you." / "My fear isn't that you'll turn. It's knowing that if you do, I'll hesitate. I'll remember that teacher. I'll remember her husband's face. I'll remember how easy it is to make the wrong call and tell yourself it was mercy. And in that half-second, you'll kill Grace." / "So I keep the blade close. Not because I don't trust you. Because I don't trust me. Because my trust in myself is broken."
> WILL *(quieter than the fire)*: "I won't hurt her. I don't know how I know it. But I won't." / ARTHUR: "I don't fully trust you. I shouldn't. You're infected, and the infected don't keep promises. I've seen it too many times." *(the nod that surprises him)* "I'll sleep near her. Between you and her. Your eyes open and there's nothing in them, I put this through your skull. No speech. No warning. No second chance. Understand?" / WILL: "Yes."
- Grace murmurs; both men still; she settles. Closing wides: bedroll between monster and child, "a man wedging a doorstop under a door that might blow open in the night"; the two watches ("tired doctor's eyes and a survivor's hand on the blade" vs "the monster's shadowed eyes and a father's terror behind them"); final locked frame on Grace sleeping between two dangerous men. VO 090.01 (closing passage, first-person condensed).
Events: CE_C04_WATCH_PACT → SAVE_C04_END → chapter card "CHAPTER 5 — BROTHER AND EMPIRE" (control does not return; C05 opens Will-absent).

### Sequencer implementation checklist
Per the Chapter 1 checklist. Additional: CHR_Arthur_Proxy debuts here — kukri is a socketed prop with a draw/sheath state machine driven by sequence events only (no gameplay access — T-C04 prop-lock test); CHR_Grace proxy gains sleep/wake state set; the long-armed Feeder rig (shared with C05's CS_C05_010) must be built once and registered under Characters/Enemies (dependency: Batch_Asset_Manifest rows AST-C04-030..034).
