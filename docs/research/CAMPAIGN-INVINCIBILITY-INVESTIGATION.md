# Campaign invincibility investigation

**Status:** investigation open; no root cause or fix confirmed.
**Scope:** compare BirchWood's preserved v1.1.3 source with the Vita fork's `main` branch. The preserved upstream branch is a read-only reference.

## Reported symptom

A player reported that campaign enemies and/or damage appeared unable to affect the player (reported as being invincible). Exiting and restarting the game reportedly restored normal behavior. This is a report to reproduce, not yet a verified engine defect. Confirm whether the player, enemies, or both were invulnerable before narrowing the diagnosis.

## Numbered investigation checkpoints

### 1.1 — Initialization and persistent state

- Trace `cheats_initialize`, `cheats_initialize_for_new_map`, game initialization, and map transitions.
- Determine whether the `cheat` globals are initialized/reset on every relevant new-game, continue, and mission-load path.
- Compare the complete function bodies between `sync/halo-ce-vita-v1.1.3` and `main`.
- **Pass condition:** each entry path begins with the intended cheat state, with no stale state carried across sessions.

### 1.2 — Player creation, respawn, and saved-game restore

- Trace `player_spawn`, `players_set_local_player_unit`, respawn, and loaded-game restoration.
- Check whether a reused/restored player unit can retain object damage flags or abnormal vitality.
- Compare fresh campaign start, checkpoint continue, mission restart, and full application restart.
- **Pass condition:** all player creation/restore paths produce a correctly damageable player unless a deliberate scripted sequence says otherwise.

### 1.3 — Damage eligibility and immunity flags

- Trace `_object_can_take_damage`, `_object_cannot_take_damage`, `_object_damage_body`, and `_object_cause_damage` in `source/objects/damage.c`.
- Identify every writer of `_object_cannot_take_damage_bit` and every writer of `cheat.deathless_player`.
- Verify that legitimate scripted invulnerability is temporary and is cleared at the correct transition.
- **Pass condition:** ordinary campaign gameplay accepts damage; only intentional, scoped immunity blocks it.

### 1.4 — Regression reproduction and Vita validation

- Record the exact mission, difficulty, game mode, whether this was a fresh start or checkpoint continue, and whether the player or enemies were invulnerable.
- Test repeated mission loads, deaths/respawns, checkpoint reloads, and full application restarts.
- Run the relevant automated checks and a VitaSDK build; test on real Vita hardware when available. Label emulator results separately.
- **Pass condition:** the symptom cannot be reproduced across the tested paths, and no intended scripted immunity is broken.

## Current source observations

- The v1.1.3 source has an explicit object-level cannot-take-damage check and a separate deathless-player cheat state. These are distinct mechanisms and must not be conflated.
- In v1.1.3, `cheats_initialize_for_new_map()` calls `cheats_load()`. That routine loads button-bound cheat strings; it does not, by itself, demonstrate that all cheat globals are reset.
- The current `main` branch retains the same relevant source files and named entry points. A full function-level diff and writer/caller trace are still required before attributing the report to either branch.
- A restart fixing the symptom is consistent with stale runtime state, but does not prove that explanation.

## Change policy

- Do not modify or rewrite the preserved BirchWood v1.1.3 baseline.
- Do not add a global immunity reset until all legitimate scripted uses and all flag writers have been traced.
- Keep each code change small, separately testable, and recorded under the checkpoint that motivated it.
- Do not call this fixed until the reproduction case passes and the relevant Vita validation is recorded.

## What would help reproduce it

Ask the reporter for the mission/level, whether they used Continue or restarted a mission, whether enemies could damage the player, whether the player could damage enemies, and whether dying/respawning or loading a checkpoint changed the behavior.
