# Campaign invincibility investigation

**Status:** a cause was found in the code and fixed on `fix/campaign-invincibility`. Not yet built as a VPK or tested on a Vita.
**Scope:** compare BirchWood's preserved v1.1.3 source with the Vita fork's `main` branch. The preserved upstream branch is a read-only reference.

## Reported symptom

A player reported that campaign enemies and/or damage appeared unable to affect the player (reported as being invincible). Exiting and restarting the game reportedly restored normal behavior. This is a report to reproduce, not yet a verified engine defect. Confirm whether the player, enemies, or both were invulnerable before narrowing the diagnosis.

## Finding: a cutscene cheat that outlived its level

- `b30` (The Silent Cartographer) has scripts that set `cheat_deathless_player` around its cutscenes. This is recorded in
  `source/hs/hs_globals_external.c`. It is the only campaign level noted as setting it, and the level right before
  `b40` (Assault on the Control Room). The Library (`c20`) comes two levels after that.
- The switch is a plain global, `cheat.deathless_player`. Before the fix nothing in a local game cleared it: not a new
  level, a restart, or the main menu. Only closing the app did, which matches the report.
- It was not part of a checkpoint either. Skipping a cutscene is a revert to a checkpoint, so a skip could jump past the
  script line that turns it off.
- While it is on, shields and health still drop, but the player cannot die. That is the symptom to look for.
- BirchWood's v1.1.3 has the same behavior, so it is inherited and not caused by this fork.

**Not confirmed:** the exact script order in `b30`, because the maps are not in this repository, and that this is what the
player who reported it ran into.

**The fix** (`source/game/script_cheat.h`, `cheats.c`): what a level's script sets ends with that level, and follows
checkpoints. A cheat the player sets in the console is left alone. Test: `port/vita/tests/run_script_cheat_test.sh`.

**The other mechanism:** scripts can also mark an object with `object_cannot_take_damage`. That mark is part of the game
state and belongs to one player body, so it does not carry into the next level. If a player takes no damage at all
(shields never drop), look there instead.

### Checking it on a Vita

1. Play The Silent Cartographer to its end, once watching every cutscene and once skipping them.
2. Continue into Assault on the Control Room and let enemies kill you. You should die.
3. Look in `halo.log` for lines starting with `cheats: deathless player`. They say when the script turned it on, and when
   it was put back. An "on" with no "off" or "put back" after it, in a later level, means there is another cause.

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
