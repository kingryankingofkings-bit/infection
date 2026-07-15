# Batch 1 Asset Manifest — Willpower

## How This Component Fits the Overall Game Build
Every binary asset Batch 1 needs, in two honest tiers: (A) **greybox proxy** — buildable inside the editor from primitives/basic materials so the full Prelude+C01 flow runs press-start-to-chapter-end, and (B) **production spec** — the external-production contract that replaces each proxy without touching logic (same asset path, same sockets, same naming). No proxy is ever labeled production. Validation after replacement: re-run T-PRE-* / T-C01-* plus T-C01-PERF-01.

## Naming and import rules
Prefixes: SKM_ (skeletal), SM_ (static), M_/MI_ (materials), T_ (textures, 4k max, BC7, sRGB for color/linear for masks), A_ (anims), AUD_ (audio, 48 kHz WAV source), NS_ (Niagara), LS_ (sequences). Import: meshes FBX 2020, +Z up, 1 uu = 1 cm, root at origin; skeletal meshes share `SKEL_Human_Proxy` where humanoid. Collision: auto-convex for props ≤ 10k tris, UCX for architecture. Nanite ON for static environment meshes ≥ 5k tris; OFF for skeletal/translucent. LODs: proxies none; production per spec below.

## Characters (proxy tier: stylized capsule-greybox with joint-matched proxy skeleton; production tier: full spec)
| Asset ID | Asset | Proxy procedure | Production spec (external dependency) |
|---|---|---|---|
| CHR-WILL-001 | SKM_Will | UE Mannequin (Manny) retinted M_Proxy_Gray; add `CarrySocket` (spine_03, offset X=18,Y=-22,Z=6) | Mixed-race male, 6'2"/220, scarred knuckles, 30s-40s; identity locks per Character_State_Ledger (never fully Caucasian/African-American, never blonde/blue-eyed, not cartoonishly muscular); 60–80k tris, 4k body/2k head textures (BaseColor/Normal/ORM), facial rig (52 ARKit-compatible blendshapes), UE5 skeleton-compatible rig; costume: jeans/wrinkled shirt/boots + festival variant + wet-hair variant |
| CHR-GRACE-001 | SKM_Grace | Scaled child proxy (Manny at 0.62 uniform is NOT acceptable for silhouette — build capsule-child greybox: 115 cm, correct child proportions, shark-pajama tint) | 6-year-old mixed-race girl, shark pajamas + zipped coat variant; 35–50k tris; hand socket `hand_r_tiger`; facial rig required (closet scene, "please don't hurt me" — highest-stakes performance in the game); tasteful-animation clause binding |
| CHR-VERONICA-001 | SKM_Veronica | Female proxy, dark-hair tint; turned variant = eye emissive black + mouth decal (restrained) | Dark-haired adult female, warm/domestic look + turned variant (blown pupils, red mouth — makeup-level, not gore-mesh); 50–70k tris; birdlike head-cock additive anim required |
| CHR-LEO-001 | Leo prop set | Sling prop (cloth bundle + blue cap SM) on Will festival proxy; nursery aftermath = cap SM only | Blue knitted cap hero prop (2k texture, knit normal detail); NO infant body mesh is ever produced — framing law forbids it |
| CHR-MIRA-001 / CHR-FEEDER-001 | Signing pair | Two suited proxies (57-year-old female posture set; tall thin gray-toned male) | Production heads/hands + seated performance rigs; Feeder: gray long-infection skin, human tracking eyes, wrist-tremor additive |
| CHR-MARCUS-001 | SKM_Marcus | Dark-suit proxy, always silhouette-lit | Executive twin (identity locks: healthy, polished, unaltered; face never fully lit in C01) |
| CHR-VECTOR-001 | Gray-windbreaker man | Proxy + gray windbreaker tint + blue nitrile glove material | Deliberately forgettable mid-40s male; glove hero texture |
| CHR-INFECTED-SET-001 | 8 infected variants (incl. frenzied-nightshirt woman, David's mother, Michael, Tommy-silhouette) | Retinted proxies + jerk-speed anim set (see A-INF below) | Fresh-turned civilians (blood-restrained); Tommy appears ONLY as silhouette per framing law |
| CHR-CROWD-001 | Festival crowd (≤40) + dream crowd cards | Instanced proxy pairs + billboard silhouettes | Low-poly crowd pack, 8 variants, LOD to imposter |

## Animation (proxy: UE starter/retarget + 12 authored blockouts; production: mocap list)
A-WILL: locomotion set, carry-Grace locomotion (upper-body override), crawl set, get-up, wardrobe/dress blockout, ring-toss throw, table-leg tear+swing (cine), heel-kick (cine), vomit (cine ×2), shower idle (cine), near-attack struggle set (cine), dream boxing combo (cine). A-GRACE: follow/run, carried cling, closet curl→embrace (cine), fall+elbow (cine), tiger hug idle. A-VER: domestic set, sick lean, turned crawl/lunge/bite (cine), drop (cine). A-INF: frenzy jerk locomotion (2 speeds), porch takedown pair (cine), feeding hunch loop (silhouette-safe), leap (cine). Production: mocap session list with those exact clip IDs, 60 fps, root-motion for cine clips.

## Environments (greybox from primitives + basic material set M_Proxy_*; production: modular kits)
| Asset ID | Set | Key contents/dimensions |
|---|---|---|
| SET-PRE-001 | Signing hall | 14×9×4.5 m; oak table 2.4×1.1 m (char-marked), 2 chairs, window wall + bullet-pock decals, rope-line stanchions, crowd cards |
| SET-C01-001 | Power house (SUB_C01_House) | 1-story: bedroom, Grace's room (closet!), nursery, hall, living room (coffee table, breakable-leg prop), kitchen, bathroom; day/evening/night dressing via Data Layers; nightlight star projector (NS_StarField spot function) |
| SET-C01-002 | Festival (SUB_C01_Festival) | 6 block-facades loop ~400 m; carousel (rotating, blue dolphin hero), Ferris wheel (rotating, distance), ring-toss booth (playable), dart booth, funnel-cake stand, 14 generic booths (3 variants instanced), string lights |
| SET-C01-003 | Streets (SUB_C01_Streets) | 320 m corridor; 12 house facades incl. Michael's (enterable threshold room) + David's porch alcove + Henderson fire house; abandoned cars (5 variants, doors-open), sidewalk crack hero trigger mesh |
| SET-C01-004 | Edge (SUB_C01_Edge) | Street-to-field falloff, dirt field 60×40 m playable pocket, burning-skyline backdrop (matte card + NS_FireGlow), festival lights distant LOD |
| SET-C01-005 | Dream cage + Syndicate office | Octagon 12 m + crowd void; office 10×7 m, window wall, desk, locked drawers, city-glow matte |

## Props
SM_Tiger (hero: proxy = orange-tint plush blockout; production = 8k-tri plush, cloth-fuzz shell material, `Object.Protected.Tiger` tag), SM_TableLeg (breakaway pair with intact table), SM_Phone (emissive timer screen material MI_PhoneTimer driven by timer channel), SM_BlueCap (hero), SM_FormulaBottle + decal spill, SM_StarMobile (animated rotation + creak AUD), SM_Sling, SM_Tylenol, ring-toss rings/bottles, festival food props, SM_Kukri deferred to Batch 2 (Arthur).

## Audio (proxy: licensed-placeholder or synth stubs clearly tagged _PROXY; production: record/license list)
AUD-PRE-001..007 (broadcast bed, teletype, radio hiss, hall tone, held-breath crowd, speaker music, treaty theme); AUD-C01-001..030 incl. crowd chant "Will Power" loop, festival walla/calliope, carousel mech, boom (2-block distance profile), city sirens (3-layer doppler), fire beds, glass/screams distants, hunt cry (signature — production must be designed, not stock), wet-tearing (low-mix), mobile creak, heartbeat-craving bed, Immortal knit (clean warm shimmer — the anti-horror cue), score stems (family theme, collapse theme, edge theme, syndicate theme). VO: full cast list per dialogue tables (Anchor, Mercer, Brock, Salter, Shortwave, Mira, Feeder, Will, Grace, Veronica, festival pair, David, caller, Marcus) — casting notes in each script.

## VFX (Niagara)
NS_CRTStatic, NS_SmokeGroundCrawl (GPU, budget 2 ms), NS_FireHouse (Henderson rig), NS_FireGlowSkyline, NS_BloodRestrained (hit flash, no gore pooling), NS_StarField, NS_CravingVignette (post-process material stack: chromatic split + throb), NS_WoundKnit (macro heal shimmer).

## UI art
Timer font (tabular numerals, red), subtitle font (high-legibility, 3 sizes), menu background (burned-festival still), prompt glyph set (KBM+pad), title cards.

## Replacement procedure (every asset)
1. Import production asset to the SAME path/name as proxy (or rename proxy to *_PROXY_OLD then fix-up redirectors). 2. Verify sockets/tags/materials slots match spec. 3. Re-run the owning scene's tests + perf test. 4. Update `Asset_Manifest.csv` row: ProxyStatus=REPLACED, date. 5. Never delete proxy source until the batch canon audit re-passes.
