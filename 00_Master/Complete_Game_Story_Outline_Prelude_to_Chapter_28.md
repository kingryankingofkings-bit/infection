# Complete Game Story Outline — Prelude to Chapter 28 (Willpower)

Ordering authority: manuscript order (rank 2) with `canonauthority.md` §4 timeline as spine (rank 3). Beat rows for PRE + C01 are fully extracted (machine-validated, zero anchor gaps — see `Story_Beat_Ledger.csv`). C02–C28 entries are the canonical major-beat spine; each is expanded to full minor-beat granularity at its batch opening under the same zero-gap validator. Status legend: ✅ full beat extraction; 🔷 spine (major beats locked, minors pending its batch).

Presentation legend: **[CS]** WILL_INACTIVE_CUTSCENE · **[GP]** WILL_ACTIVE_GAMEPLAY · **[HY]** WILL_ACTIVE_HYBRID. Control owner is always Will or None.

---
## PRELUDE — The Fall and the Treaty ✅ (14 beats, all [CS] — Will absent from the entire Prelude)
Playable presentation: single master cutscene `CS_PRE_010` in `MAP_PRE_Cinematic`, played from New Game before Chapter 1. Two scenes:
- **SCN-PRE-01 Broadcast Montage** — BEAT-PRE-0010…0090: WNYT Outbreak Day feed (anchor + Mercer's death on air + shelter-in-place); CDC pathology note (1-hour CNS takeover, containment failed); NPR three-weeks (frenzy fades, some come back; hunger stays, animal blood feeds it); Johns Hopkins month four (mutations unpredictable; regeneration pattern designated **Immortal**, rumored only); Kansas shortwave taxonomy (**Bleeder / Feeder / Roamer**); pre-signing shortwave (**Free Flesh Accords**; "The alternative to peace is extinction. Choose.").
- **SCN-PRE-02 The Signing** — BEAT-PRE-0100…0140: New Albany, two years after Outbreak Day. Mira Chen and the Feeder representative at the scavenged oak table; the wrist tremor; "Your hand is steady." / "Yours isn't."; the signing; "It doesn't bring anything back."; "We chose not to kill each other today. Tomorrow we choose again."; the held-breath crowd; "Tomorrow, then." Music keeps playing.
Exit state → Chapter 1 title card; world flags: WORLD_ACCORDS_SIGNED.

## CHAPTER 1 — New Bakersfield ✅ (36 beats; full detail in Story_Beat_Ledger.csv)
- **SCN-C01-01 Dream Cage** [CS `CS_C01_010`] 0010: the cage, the hook, the chant, "he stepped in to finish it" — cut on Grace's voice.
- **SCN-C01-02 Morning at Home** [GP `GS_C01_010`] 0020–0040: wake with Grace; festival promise; family banter; Will's interior truths (VO): fatherhood beyond the cage; "The infection didn't have a jaw he could break."
- **SCN-C01-03 Spring Festival** [GP `GS_C01_020` + HY] 0050–0110: establishing walk (Leo in sling, tether habit); carousel dolphin vignette; **[HY `HY_C01_010`] ring-toss — tiger won (protected object origin, CE_C01_TIGER_WON)**; tea-party banter; **[HY `HY_C01_020`] gray-windbreaker vector observation (touch–move pattern)**; Veronica's "too much sun"; leave early.
- **SCN-C01-04 Home, Evening** [GP `GS_C01_030` → HY `HY_C01_030`/`CS_C01_020`] 0120–0130: Tylenol/pajamas/tiger's side of the bed/Leo settled; shower; the boom; screams; water killed.
- **SCN-C01-05 The Turn** [GP micro + HY `HY_C01_040`, `HY_C01_050`] 0140–0210: audio-led approach; **Veronica reveal over the crib (Leo dead)**; scripted bite to Will's left forearm; sirens; hallway control restored; **coffee-table-leg kill (single mandatory interaction, swing scripted)**; shock hold; wound examination; **57:00 timer set — persistent HUD countdown starts**.
- **SCN-C01-06 Finding Grace** [GP `GS_C01_040` + HY] 0220–0250: "Find Grace"; nursery doorway vignette (vomit; the cap; the mobile); **closet scene ("It's Daddy, baby. Just Daddy.")**; dress; **mandatory tiger pickup gate (CE_C01_TIGER_CARRIED — never clears)**; carry Grace out.
- **SCN-C01-07 Escape** [GP `GS_C01_050` + HY] 0260–0310: burning streets traversal (timer 54:12); David/mother protected vignette; **Michael's house threshold reveal (feeding) [HY `HY_C01_080`]**; infection stage 1 input degradation; **scripted trip — Grace's elbow, hunt cry, frenzied woman; "Protect her" heel-kill [HY `HY_C01_090`]**; run (48:33).
- **SCN-C01-08 The Edge** [CS `CS_C01_030`] 0320–0350: edge of town collapse (44:51 — twelve minutes; "hotter than the rules allowed"); craving wipes the world; **near-attack on Grace; "No, Daddy. Please don't hurt me."; the stop; Immortal onset — the bite seals; blackout mid-lunge**. Never player-driven.
- **SCN-C01-09 Mr. Syndicate** [CS `CS_C01_040`] 0360: the office above the dead world; "deployment proceeding within parameters"; eighty-percent saturation; collection teams to the interior line; "I'll find it. No matter what it takes."
Exit state → C02 entry: Will unconscious at town edge, Immortal(Onset), Grace present with tiger, Veronica dead, Leo dead, Syndicate revealed to the player only.

---
## CHAPTER 2 — The Doppelganger ✅ (26 beats; full detail in Story_Beat_Ledger.csv)
- **SCN-C02-01 Breathing Street** [GP `GS_C02_010` + HY `HY_C02_010`] 0010–0050: mindscape arrival (bruised-plum sky, skin pavement); unscarred-hands inspect; **doppelganger reveal ("They were never real." / "There's only hunger now.")**; unwinnable mirror fight; the clinch ("Not victory. Not survival. Relief.").
- **SCN-C02-02 White Room** [HY `HY_C02_020` → CS `CS_C02_030`] 0060–0080: human hands restored; the relief temptation ("Just let me drive."); "Grace."; the perfect-father offer; **"No."** (CE_C02_RELIEF_REFUSED).
- **SCN-C02-03/04 Guilt / Grief Trap** [CS `CS_C02_040/050`] 0090–0120: "You're guilty."; the false home — Leo whole, Veronica reading; "She wouldn't want me to abandon our daughter so I could play house with a ghost." (GRIEF_REFUSED).
- **SCN-C02-05 Horde & Arena** [HY `HY_C02_040` + CS `CS_C02_060/070`] 0130–0160: free-kill dream horde; the octagon; the power flood; "Power isn't the problem. It's what power costs." (POWER_REFUSED).
- **SCN-C02-06 The Truth** [CS `CS_C02_080/090/100`] 0170–0200: older Grace laughing with a stranger; "safer isn't the same as loved"; "I can stay. That's the one thing you can't do." (ABANDON_REFUSED).
- **SCN-C02-07 Shatter** [CS `CS_C02_110`] 0210–0220: "I only need one." / "Then come back tomorrow."; **"DADDY!"** shatters the dream (DOPPEL_STANDING_THREAT).
- **SCN-C02-08 Wake** [CS `CS_C02_120` + HY `HY_C02_050/060`] 0230–0260: three seconds in the world; the throw-away; apology crawl; **the embrace and the eye-reading**; the pain arrives; bite erased; reflection vignette at the car; walk out east.
Exit → C03: Will Immortal_Active carrying Grace east; four refusals logged; world unchanged.
## CHAPTER 3 — The Syndicate's Web ✅ (16 beats, all [CS] — Will absent from the entire chapter)
- CS_C03_010 doctrine montage (shortages as weapons; "A wall is only a wall until someone controls the gate."); CS_C03_020 Reginald + the four dead colonies + **the gray-windbreaker payoff**; the Miles crack; CS_C03_030 **"stopped himself"** report → "Find him." / "He's both. Which is precisely why no one else touches him."; CS_C03_040 Mira's call (she ends unconvinced; **Tao seeded** in Reginald's private thought); CS_C03_050 **the gold pin** ("Take him alive… I taught the world how to break. I'd like to know how this one learned not to.").
Exit → C04: player knowledge advanced massively; SYN_KNOWS_WILL still false; gold pin on the wall.
## CHAPTER 4 — The Road ✅ (30 beats; Will present and active throughout — 8 GP / 22 HY)
- **SCN-C04-01/02** carry east ("Is Mommy coming?" / "No, baby."); dumpster hide (nail-drag pass); first free-hand kill (jab-jab-cross + neck twist); flee.
- **SCN-C04-03/04/05** basin bypass; forage/hunt; **near-feed checked by "Daddy?"**; the family drawing gouged out; **the daddy-shark story (complete)**; night hunts; **the turtle mercy ("Everything heals on you now. But it still hurts. Doesn't it?" / "Yes.")**.
- **SCN-C04-06/07** **Arthur Hawks** ("She is only a child, you monster." → "This is my daughter." → canteen → "Willpower" recognition); Accords/Roamer lore; "Which one am I?" / "Maybe both."
- **SCN-C04-08/09** three-Feeder attack; **the long-armed one escapes (C05's messenger)**; "I can't feel right." — **sensation loss, palms (§3.3.6 clock starts)**; bean-tin camp; **the watch pact ("No speech. No warning. No second chance." / "Yes.")**.
Exit → C05: party of three at the dry-wash camp; blade bare across Arthur's knees.
## CHAPTER 5 — Brother and Empire ✅ (24 beats — 15 CS Will-absent, then 2 GP / 7 HY road)
- **CS block:** tower arrival (the long-armed Feeder reports); **"William Power. Willpower." — SYN_KNOWS_WILL flips true**; "That breaks the foundation…"; Voss name-drop; **Miles** (blue corridor; Accelerate wreckage; "You also told me to run."; the transfusion plan — "His blood into your veins."; the hand that stops at the throat; **"I want the asset retrieved today. Alive."**; alone: **"I need to activate Immortal first."**); Jonas's porch ("Because if he can choose, the rest of us have fewer excuses.").
- **Will block:** montage legs + notebook + "bad at sleeping" camp; **desert gold** ("Do I look like Mommy?" / "You look like you. And that's better."); Grace's decline; **the collapse** (Arthur's diagnosis; the shop name; "The rest of the way."); **the sprint**; the gate ("Please." — rifles; the flower holds).
Exit → C06: Grace critical at the New Ogden gate; Arthur inbound alone.
## CHAPTER 6 — Slugs, Bugs, and the Plants They Love ✅ (16 beats — 1 GP / 14 HY / 1 CS)
- **SCN-C06-01/02** triage (silent alarm heard); peaches dread; **Blake** ("It's you. The anomaly."); **"Take him alive… And take the child. She's the leash to the beast."**
- **SCN-C06-03** **spontaneous Behemoth expression** ("Marvelous."); the two-Behemoth fight (Blake naming Weaver/Brute mid-fight); **protective surge ("No.")**; the Weaver intercept and finisher ("You adapted mid-fight.").
- **SCN-C06-04/05** **"Yes, I do. I'm Daddy."**; escape to the shop; Nikki ("That'd be trouble."); **Blake identified** ("…the most interesting thing she's ever seen."); the knob sequence; packs; **the tunnel ("Dark's better than Blake.")**; the floor seals.
- **SCN-C06-06** [CS] Blake's report; **the red cluster around the gold pin**; "Document it better." / "I'll handle the next phase myself."
Exit → C07: party in the sealed tunnel (left-wall rule live); Behemoth plating permanent; Blake active.
## CHAPTER 7 — The Breaking Point 🔷 (Batch 3)
New Albany interior: Mira, Reginald, Tao; Maya and Thomas grief; Accords under strain. Will-absent → cutscene chapter with possible Will-side road interludes per full-text extraction.
## CHAPTER 8 — Old Edgemont 🔷 (Batch 3)
False sanctuary; safety signs can lie; Will's distancing pattern vs. Grace's refusal of abandonment-as-protection; mutation cost accumulates.
## CHAPTER 9 — Kalamazoo Station 🔷 (Batch 3)
Seventeen-day walk compressed per travel logic (§3.3.8); Rebecca exposes Will publicly; **Grace and Arthur captured → Paris Correctional Facility; Will taken separately toward Reno Command**.
## CHAPTER 10 — Reno Command to Paris Correctional Facility 🔷 (Batch 3)
Will wakes chained in the van ("Grace is not there"); brute-force escape; interrogation; redirect to Paris.
## CHAPTER 11 — The Deal 🔷 (Batch 3)
Reno Salt Bowl: Marcus ⇄ Dax (Roamer king); the Salem-lot price. Will absent → cutscene chapter.
## CHAPTER 12 — The Reckoning 🔷 (Batch 4)
Paris flesh-farm rescue: overwhelming force, no triumph — damage, hunger, Grace-shaped necessity; New Albany pressure tracking; rescue restores Grace, not safety.
## CHAPTER 13 — Clarkdale 🔷 (Batch 4)
Gate managed by Arthur; Grace defends Will ("father, not monster"); Arthur's full family acceptance; blade-down trust; **the mercy promise**; Harrison Cole allies; Rae's vehicle.
## CHAPTER 14 — New Knoxville 🔷 (Batch 4)
Bleeder-only fortress transit; Will under tarp/cargo; civilization intact at the price of excluding bodies like his.
## CHAPTER 15 — Sutton 🔷 (Batch 4)
Grace's temporary childhood (Ruth's care, Lila, the blue scarf, **Ruth's satchel**); Sara names the cellular war; hunger too loud to stay; Doppelganger tempts abandonment; Grace chooses him.
## CHAPTER 16 — The Fall 🔷 (Batch 4)
Miles confronts Marcus; Cole radios Mira; Blake's injection works; **Miles kills Marcus (forty-second-floor window)**; Bethany's survival-mode switch. Will absent → cutscene chapter.
## CHAPTER 17 — Grace 🔷 (Batch 5)
Grace overhears the New Albany plan; runs alone (satchel, tiger, photo, scarf); infected deer/bear; Syndicate scouts capture her (tiger report identifies her); **she cuts her arm to lay a blood trail for Hound**; Will's rescue and re-loss (armored truck); taken toward Miles; Will/Arthur split (Arthur → New Albany, Will → Grace). NOTE: Grace-POV sections are Will-inactive → fully scripted cutscenes; no Grace control ever.
## CHAPTER 18 — New Albany 🔷 (Batch 5)
Arthur at the western gate under rifles; makes Grace real to Mira; Mira's brutal-clear policy (Grace protectable; Will kill-on-sight).
## CHAPTER 19 — The Swarm 🔷 (Batch 5)
Will alone: layered-scent tracking (diesel, suppressant, cattle blood, Grace's blood); Sister Agnes's chapel — small-scale chemical command; Will disrupts it (Voss setup).
## CHAPTER 20 — Reno Forward Camp 🔷 (Batch 5)
Rescue at Miles's field camp; Grace's anger about the planned leaving; Arthur's daughter grief; **the changed handhold (outside edge of the gray palm)**.
## CHAPTER 21 — The Blood 🔷 (Batch 6)
Mobile lab: Blake identifies the stack (Immortal, Weaver, Hound, Behemoth, Accelerate, Brute, Denser); what cannot be copied: fatherhood, restraint, pheromone negation.
## CHAPTER 22 — The King and the Twin 🔷 (Batch 6)
Miles ⇄ Dax in the bowl; forces aimed at New Albany; Bethany carries the quiet tungsten counterstroke.
## CHAPTER 23 — The Hour 🔷 (Batch 6)
Grain-elevator ambush (Brute-enhanced field commander); Will's last pre-loss Accelerate window; **Arthur saves Grace, is bitten, asks for mercy while still himself; Will gives it**; satchel transition (Ruth's → Arthur's canvas satchel); **Doppelganger strips Immortal**; Will wakes breakable.
## CHAPTER 24 — The Siege 🔷 (Batch 6)
Dax's Roamers at the wall before light; Tao tried and executed ("I'd do it again"; Mira looks away); Voss waits south. Will absent → cutscene chapter.
## CHAPTER 25 — The Approach 🔷 (Batch 7)
Will dying without Immortal: cracked Behemoth armor, unhealing wounds; Grace holds the altered hand the new way and pulls him toward the gate. **Final approach walked, never sprinted (§3.3.7).**
## CHAPTER 26 — The Horde 🔷 (Batch 7)
Voss releases eleven thousand from the southern ridge; Will's pheromone negation gets him close; Voss killed; horde disperses; **Miles steps into the final path — seven mutations deep, healing while Will bleeds**.
## CHAPTER 27 — Miles 🔷 (Batch 7)
Miles opens with Accelerate across ten yards; Will cannot answer with speed; the New Bakersfield truth used as a weapon; Will fights as a father, not the stronger mutant; **Bethany's tungsten-core slug to the foramen magnum kills Miles**.
## CHAPTER 28 — The Gate 🔷 (Batch 7)
The gate closes after Grace steps through; Will outside — alive, broken, hungry, unhealed; the mouthed "I love you" Grace reads because she learned his silence; Grace speaks for Will to Mira; the window, the tiger, the dead man's satchel; "He always comes back for me. He always comes back."

## Reconciliation status
- PRE+C01: two-way anchor⇄beat reconciliation PASSED (script-enforced; zero orphans both directions).
- C02–C28: anchors exist and are hashed; orphan-freedom is enforced at each batch by the same validator before the batch may close.
