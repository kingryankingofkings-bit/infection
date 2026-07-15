# Prelude Cutscene Scripts — CS_PRE_010

## How This Component Fits the Overall Game Build
CS_PRE_010 is the game's opening statement and the only content between New Game and Chapter 1. It delivers every world rule the HUD and story will later assume. It is played by `UWillCutsceneSubsystem` (registered by BP_WillFlowConfig), locks input via the controller's CutsceneLocked mode, applies `WORLD_ACCORDS_SIGNED` via its end event track, and hands off to Chapter 1 through ChapterFlow. Downstream dependents: the C01 infection timer (public numbers), all taxonomy references, the C28 New Albany payoff. Failure appears as: skippable on first run, missing subtitle rows, or Chapter 1 loading without the flag. Validated by T-PRE-001…005.

---
## CS_PRE_010 — "The Fall and the Treaty"
- **Cutscene ID:** CS_PRE_010 · **Title:** The Fall and the Treaty · **Chapter:** PRE
- **Source anchors:** SRC-PRE-P0001..P0064 · **Canon events:** CE-PRE-0010..0140
- **Location:** media surfaces (S010–S090); LOC_NEW_ALBANY_HALL (S100–S140) · **Time:** Outbreak Day → Year 2
- **Duration target:** 6:30 · **Sequence asset:** `/Game/Willpower/Cinematics/Prelude/LS_CS_PRE_010`
- **Characters:** Anchor (VO), Diane Mercer (VO), Brock (VO), Dr. Salter (VO), Shortwave Voice (VO), Mira Chen, Feeder Representative
- **Required assets:** SET-PRE-001 hall, MED-PRE-001..005 media plates (proxy: emissive planes), CHR_Mira_Proxy, CHR_FeederRep_Proxy, AUD-PRE-001..007, DT_Subtitles_PRE
- **Entry state:** New Game, clean · **Exit state:** WORLD_ACCORDS_SIGNED=true; advance C01; SAVE_PRE_DONE
- **Skip:** refused on first viewing; afterwards hold-to-skip → GoToEndAndStop (event tracks still fire)
- **Input lock:** full (CutsceneLocked) · **Player visibility:** n/a (no pawn)

### Shots
**S010 (0:00–0:35) — WNYT feed.** Black → CRT static → handheld news footage (proxy: emissive plane + camera shake). Lower third: "WNYT CHANNEL 13 · ALBANY, NY · LIVE". Audio: crowd chaos distant, three gunshots at 0:24.
> ANCHOR: "We're going live to Temple Street, where police are responding to what's being called a mass attack. Diane, can you hear me?"
> MERCER *(breathing hard)*: "I'm here. Something is wrong down here. Thirty, forty people, tearing into the farmers market. They're biting. A man just —" *(retching)* "— he opened a woman's throat and kept moving."
> ANCHOR: "Diane, get to safety."
> MERCER: "Police are firing. Three rounds into a man's chest and he did not fall. Did not slow." *(screaming, close)* "They're running at us. Get back, get—"
> ANCHOR: "Diane? Diane, are you there?"
*(long pause; feed to static)*
> ANCHOR: "We've lost the feed. Shelter in place. Lock your doors. Do not travel. This is not a drill."

**S020 (0:35–0:40) — Title beat.** Static collapses to a single scanline. Text card: "OUTBREAK DAY".

**S040 (0:40–1:15) — CDC document.** Slow push across a typewritten internal note, redaction bars, coffee ring; clinical VO-less presentation — text renders line by line with teletype audio:
"Agent reaches the central nervous system inside the hour. Higher reasoning suppressed. Rage and hunger remain. / The infected attack anything alive. / When nothing living is near, they turn on each other. / Vector unknown. / Containment failed."

**S050 (1:15–1:55) — NPR radio.** Dark studio waveform visual; card "THREE WEEKS LATER".
> BROCK: "Doctor Salter, the reports say the infected are eating people, and that they can't be reasoned with."
> SALTER: "First week, yes. Total collapse of the person. Then the frenzy fades. Some come back. Almost all the way."
> BROCK: "And the hunger?"
> SALTER: "Stays. A craving, not always a compulsion. Animal blood can feed it. That matters more than anything else we've found."
> BROCK: "Coexistence. Millions are dead, Doctor. Forgive me if that sounds like surrender."

**S060 (1:55–2:30) — Johns Hopkins note.** Research-log page, month four; text-render treatment: cattle-blood satisfaction finding; "The virus keeps rewriting the host. Mutation outcomes remain unpredictable."; regeneration pattern — bullet wounds closing in minutes, aging arrested; card-emphasis on: "Designation: Immortal. / Rumored only. No living case confirmed."

**S070 (2:30–3:10) — Kansas shortwave.** Radio dial glow, wind, carrier hiss; month nine.
> SHORTWAVE VOICE: "If you're hearing this, you're alive. That makes you lucky and a target. Learn the names. Healthy, uninfected — Bleeder. Carrying the virus, mind intact — Feeder. The ones who never came all the way back. The packs. The ones that hunt us like livestock — Roamers. New world. New rules. Learn them, or die by them."
On each term, a stark typographic card: BLEEDER / FEEDER / ROAMER.

**S090 (3:10–3:45) — Pre-signing shortwave.** Same treatment, colder.
> SHORTWAVE VOICE: "For two years we have hunted each other across the dead places. The Roamers grow. No walls hold them. No treaty binds them. If they ever unite under a single leader, no Bleeder settlement survives the year. There is a treaty being written. The Free Flesh Accords. The alternative to peace is extinction. Choose."
Hold one second of silence on "Choose."

**S100 (3:45–4:20) — The hall.** First full-3D shot. 35 mm, slow dolly through the hall doorway: the scavenged oak table ("scavenged out of a furniture store that burned in the third riot" — establishing VO omitted; visual storytelling: char marks on table edge). Mira seated; across her the Feeder representative — tall, thin, gray with long infection, eyes tracking. Card: "NEW ALBANY — THE SIGNING · TWO YEARS AFTER OUTBREAK DAY".

**S110 (4:20–4:50) — The tremor.** 85 mm insert: his wrist; a faint tremor. Cut to Mira's steady hand on the pen. Her face: it frightens her more than rage would.
> FEEDER REPRESENTATIVE: "Your hand is steady."
> MIRA: "Yours isn't."
> FEEDER REPRESENTATIVE *(looking at the tremor as if it belongs to someone else)*: "The craving never fully stops. You learn to carry it. Like grief."

**S120 (4:50–5:30) — The signing.** Overhead insert: her signature, first page, then the rest (page-turn rhythm). He signs after her, letters neat and practiced.
> MIRA: "I want to believe this brings the world back."
> FEEDER REPRESENTATIVE: "It doesn't bring anything back."
> MIRA: "Then why sign?"

**S130 (5:30–6:00) — The rope line.** His gaze through bullet-pocked glass: Bleeders on one side, Feeders on the other, rendered as two silhouette crowds with a gap between.
> FEEDER REPRESENTATIVE: "Because I'm tired of counting bodies. We chose not to kill each other today. Tomorrow we choose again. That's the whole treaty."

**S140 (6:00–6:30) — Held breath.** Exterior: the crowd makes a sound — not a cheer; the sound of a held breath (audio design: inhale swell, no release).
> MIRA: "Tomorrow, then."
> FEEDER REPRESENTATIVE: "Tomorrow."
Music keeps playing under the fade (distant, source-lit speaker warble). Fade to black → title: "WILLPOWER" → "CHAPTER 1 — NEW BAKERSFIELD".

### Event tracks
| Time | Event |
|---|---|
| 6:28 | CanonState.SetFlag(WORLD_ACCORDS_SIGNED, true) |
| 6:29 | SaveSubsystem.WriteCheckpoint(SAVE_PRE_DONE) *(fires after playback state clears — bound to OnCutsceneFinished, not an in-sequence save)* |
| 6:30 | ChapterFlow.AdvanceToChapter(Chapter01) |

### Audio/Music/VFX/Lighting summary
AUD-PRE-001 broadcast bed, 002 teletype, 003 radio hiss beds, 004 hall room tone, 005 crowd held-breath, 006 distant speaker music, 007 score ("treaty theme" — quiet, unresolved). VFX: CRT static, dust motes (hall). Lighting: media shots emissive-only; hall late-afternoon single-key (see map doc).
### Subtitles
Every quoted line above = one row in `DT_Subtitles_PRE` (IDs PRE.010.01–PRE.140.02), speaker-labeled, timed to VO length +300 ms, honoring profile size/background settings.
### Validation
T-PRE-001…005 (`..\Batch_Test_Plan.md`); canon audit maps every shot to its anchors (S010→P0002-P0010 … S140→P0060-P0063).
