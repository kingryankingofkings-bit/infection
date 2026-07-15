# Mutation State Ledger — Willpower
Authority: `canonauthority.md` §3.3.4–§3.3.7. Runtime owner: `UWillMutationComponent` (state machine; save-serialized).

## Canonical stack and unlock spine (immutable gates)
| Mutation | Canonical unlock | Batch 1 state |
|---|---|---|
| Immortal | C01 end — onset during the near-attack (bite seals) | **Onset** at CE_C01_IMMORTAL_ONSET; no gameplay ability yet (Will is unconscious immediately after) |
| Weaver / Hound (early pattern) | C04 identified by Arthur | Locked |
| Behemoth / Brute / Weaver eruption | C06 hospital fight | Locked |
| Hound (full tracking) | Road chapters; load-bearing in C17/C19 (blood trail) | Locked |
| Accelerate | **Dormant until after Kalamazoo (C09) — §3.3.7**; last usable window ends at C23 (pre-Immortal-loss) | Locked; enforcement flag prevents any pre-C09 activation |
| Denser | Later; never double-stacks weight with Behemoth (§3.3.4) | Locked |
| Pheromone Negation | Human/epigenetic, not viral; expressed vs. Sister Agnes (C19) and Voss (C26); uncopyable | Passive lore; no Batch 1 runtime |
| IMMORTAL_STRIPPED | C23 after Arthur's death (Doppelganger) | Locked; post-strip healing ≤ human baseline, later wounds permanent |

## Engine-facing laws (validation-enforced, all batches)
1. No skill tree, no XP, no player-elective unlocks — mutation is a progressing condition driven by canon-event flags only.
2. Pain is never suppressed: every mutation activation includes pain feedback (audio/haptic/post-process), per §3.3.6.
3. Sensation-loss progression starts C04 ("thin glove") and only increases; end state = tenderness unreadable, violence still registers.
4. More-than-three-mutations survivability is unique to Will (Immortal subsidy); no NPC except Miles (post-serum) may carry a suite.
5. Debug unlocks live behind `WillPower.Debug.*` cvars compiled out of Shipping (no shipping contamination).

## Batch 1 runtime data
`EWillMutationState` (C01 scope): `Human` → `Infected_Stage1` (numb fingers; input weight +) at BEAT-C01-0290 → `Infected_Stage2` (leg failure; forced crawl) at BEAT-C01-0300/0310 → `Immortal_Onset` (cutscene-applied) at BEAT-C01-0350. Save-serialized as `MutationState` + `InfectionElapsedSeconds`.

## Batch 2 updates (C02–C06)
- `Immortal_Active` at C02 wake (BEAT-C02-0230): bite fully erased (CE_C02_BITE_ERASED); pain law §3.3.6 in full force ("It simply became the world").
- **Weaver named** by Arthur at BEAT-C04-0240 ("That reads like Weaver strain… Maybe both.") — naming only; the pre-thought dodge assist had been visibly active since the C04 fights (defensive assist, never auto-attack).
- `Sensation_Loss_1` at BEAT-C04-0270 ("thin glove fitted just under the surface" — palms: pressure yes, texture no). Law 3 clock started; only increases.
- **Brute named** by Blake mid-fight at BEAT-C06-0070 ("Brute too. What are you?").
- `Behemoth_Expressed` at BEAT-C06-0060 (spontaneous, no induction, no collapse — Blake's "Marvelous."): permanent gray plating past the wrists (`M_Will_BehemothPlating`), rig widen, weight audio, camera +4 cm, Heavy strikes unlocked. "Will wore his mass like a debt called in early" — the plating is a cost surface, not a power fantasy (tunnel scrape beat, knee/shoulder toll VO).
- Syndicate knowledge: Immortal+Weaver confirmed C05 (Feeder report); Brute/Weaver/Behemoth suite confirmed C06 (Blake report). Accelerate remains dormant (§3.3.7 enforcement flag verified untouched this batch); the only Accelerate content in batch scope is Miles's historical wreckage (C05) — no Will access.
