# Master Content Dependency Graph — Willpower (Batch 1 content)

```
MAP_Boot ─ loads → UI_MainMenu ─ NewGame → MAP_PRE_Cinematic
MAP_PRE_Cinematic ─ plays → LS_CS_PRE_010 (Level Sequence) ─ needs → DLG_PRE_010..070 (subtitle table), AUD_PRE_* (VO/ambience), SET_PRE_SigningHall (greybox set), CHR_Mira_Proxy, CHR_FeederRep_Proxy
CS_PRE_010 end → ChapterFlow.AdvanceTo(C01) → MAP_C01_NewBakersfield
MAP_C01_NewBakersfield (persistent) ─ streams → SUB_C01_House, SUB_C01_Festival, SUB_C01_Streets, SUB_C01_Edge
  Data Layers: DL_C01_Day, DL_C01_Evening, DL_C01_Night_Collapse
  MAP_C01_DreamCage (cold-open pocket map or sequence-only set inside persistent map — see ADL note in chapter doc)
  MAP_C01_SyndicateOffice (small cinematic set)
LS_CS_C01_010 (dream) ─ needs → CHR_Will_Proxy, CHR_Brazilian_Proxy, SET_Cage, AUD_CrowdChant
GS_C01_010 ─ needs → SUB_C01_House(day), CHR_Grace_Proxy, CHR_Veronica_Proxy, DLG_C01_020/025, IA_* input set
GS_C01_020 ─ needs → SUB_C01_Festival, crowd proxies (≤40), rides (carousel, Ferris), booth instances, CHR_Leo_Prop(sling), CHR_VectorMan_Proxy, DLG_C01_030..080
HY_C01_010 (ring-toss) ─ needs → BP_RingTossGame, OBJ_TIGER asset, LS_CS_HY_C01_010
HY_C01_020 ─ needs → LS_CS_HY_C01_020 (focus vignette)
GS_C01_030 ─ needs → SUB_C01_House(evening), interaction chain actors (Tylenol, pajamas, crib)
CS_C01_020 ─ needs → bathroom set, boom audio, fire lighting rig
HY_C01_040/050 ─ needs → CHR_Veronica_Turned_Proxy, nursery/bedroom night dressing, OBJ_TABLE_LEG, LS_CS_HY_C01_040/050, UI_HUD_InfectionTimer
GS_C01_040 ─ needs → OBJ_TIGER pickup gate, closet interactive, LS_CS_HY_C01_060/070
GS_C01_050 ─ needs → SUB_C01_Streets(night), vignette actors (David pair; Michael/Sarah/Tommy set), infected group proxies, LS_CS_HY_C01_080/090
CS_C01_030 ─ needs → SUB_C01_Edge, burning-skyline matte/FX, LS + facial-performance placeholders, DLG_C01_180/185
CS_C01_040 ─ needs → MAP_C01_SyndicateOffice, CHR_Marcus_Proxy (silhouette-lit), DLG_C01_190
All maps → NavMesh volumes, checkpoint actors (SAVE_C01_*), blocking volumes (linear corridor), audio banks, DT_Subtitles_C01
```
Asset-level detail (budgets, import settings, proxy procedures) lives in `..\01_Batch_01_Prelude_Chapter_01\Batch_Asset_Manifest.md`.


## Batch 2 content edges (summary; full map in `..\02_Batch_02_Chapter_02_to_06\Batch_Dependency_Map.md`)
MAP_C02_Mindscape - needs -> mindscape material kit, SUB_C01_House (bedroom re-dress), MAP_C01_DreamCage (arena 2x), CHR_Doppelganger, DT_Subtitles_C02
MAP_C04_RoadEast / MAP_C05_HighDesert - need -> PCG_C04_Scrub/PCG_C05_HighDesert (seeds 4001/5001), BP_HideDumpster, BP_CampSite, CHR_Arthur, enemy set, DT_Subtitles_C04/05
MAP_C05_SyndicateTower - needs -> office/blue-corridor/suite kits, CHR_Miles/Reginald/LongArm proxies, MED plates; reused by C10/C12/C16/C22
MAP_C06_NewOgden - needs -> clinic destructible set, shop hero set, BP_TunnelMechanism, CHR_Blake/Nikki, Behemoth/Weaver rigs, BP_Encounter_C06_Hospital
SM_SynMapWall - persistent state chain -> gold pin (CS_C03_050) -> red cluster (CS_C06_070) -> all later office scenes
