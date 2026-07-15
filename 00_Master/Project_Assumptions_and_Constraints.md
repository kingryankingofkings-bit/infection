# Project Assumptions and Constraints — Willpower

## Hard constraints (user-mandated, immutable)
1. **Will Power is the sole playable character, Prelude → Chapter 28.** Control owner of every beat is `Will` or `None`. Any other value fails validation.
2. Every Will-inactive section is a fully scripted, non-playable cutscene with a complete script.
3. Canon is binding: actors, places, times, witnesses, knowledge states, revelation order, object possession, injuries, deaths, and the ending are unchangeable. Gameplay may expand inputs, never outcomes. Optional interactions are canon-neutral.
4. Linear story-driven 3D game; player movement heavily corridor-restricted so progression follows the manuscript route.
5. Fixed 7-batch partition per `Batch_Plan.md`.

## Declared project decisions (ADAPTATION_IMPLEMENTATION_DECISION entries live in Adaptation_Decision_Log.md)
- **Project name/slug:** `Willpower` — from `canonauthority.md` §1.1. NEW OUTPUT at `C:\Users\Kingr\Music\INFECTION\Willpower\`.
- **Engine:** UE 5.4.x (pin + verification protocol in `UE5_Version_Pin.md`).
- **Language split:** C++ runtime framework (game instance, subsystems, save, chapter flow, character, controller, interaction, canon-event bus) + Blueprint/Data Asset content layer (scenes, triggers, sequences, UI). Rationale: deterministic, diffable, testable core; designer-editable content.
- **Target platform:** Windows 64-bit (the only platform available to this workspace). Development config for iteration; Shipping for release.
- **Input:** Enhanced Input (UE5 standard). Keyboard/mouse + XInput gamepad.
- **World:** Chapter maps (not one open world). Chapter 1 uses one persistent map with streamed sublevels + Data Layers; World Partition is NOT used for C01 (six rebuilt blocks + interiors fit comfortably in streamed sublevels; WP re-evaluated for road chapters in Batch 2+).
- **Rendering:** Lumen GI + reflections, Nanite for static environment meshes, VSM shadows; scalability tiers defined in Batch 1 performance spec.
- **Cinematics:** Level Sequences via Sequencer; one master sequence per cutscene ID.
- **Audio:** MetaSounds for runtime synthesis/mix logic; standard SoundCues acceptable for one-shots in proxy phase.
- **Saves:** Custom `USaveGame` schema with explicit versioning (see save component spec).
- **Proxy policy:** All characters/props/environments ship first as engine-primitive greybox proxies with exact replacement specs; no proxy is ever labeled production.

## Environmental constraints (honest)
- UE5 absent on this machine → all editor/packaging steps are authored as deterministic procedures with acceptance criteria and are `BLOCKED_WITH_REASON: engine absent` for execution evidence. All text-based project files (`.uproject`, `Config/*.ini`, `Source/**`, data JSON/CSV) ARE created for real in this workspace and are valid on arrival of the engine.
- Binary assets (.uasset, meshes, textures, audio) cannot be fabricated as files here; each has a full production spec + proxy construction procedure (editor steps) in the batch asset manifest.
