# How this fork stays separate

Halo CE Wonka is its own line of the Vita port. It started from BirchWood's 1.1.2 and does not follow his releases.

| | Halo CE Wonka (this fork) | BirchWood's Halo CE Vita |
| --- | --- | --- |
| Name on the Vita | Halo CE Wonka | Halo CE |
| Title ID | `HCEW00001` | `HCEV00001` |
| Versions | 2.0.0-beta.1 and up | 1.0 to 1.1.3 |
| Updates come from | this repository's Releases | his Releases |
| Shader cache folder | `shaders-wonka` | `shaders` |

The first three are set in one place: `port/vita/include/vita_version.h`.

## What the two still share

- **Game files, saves and settings.** Both use `ux0:data/haloce-vita`, so the maps are not needed twice. Back up
  `ux0:data/haloce-vita/saves` before using both: either one can overwrite the other's campaign save.
- **Multiplayer.** The network version and the ad hoc ID (`HCEV00001`) are unchanged, so players of both are meant to find
  each other. Still to be tested with the new title ID.
- **The crossplay version table and the tester list.** BirchWood publishes and signs these, and this fork reads his.

## Rules

- `main` does not merge `sync/halo-ce-vita-v1.1.3` or any upstream release. That branch is a read-only reference.
- A single upstream fix may be copied when it is needed. Name the original commit and author in the commit message.
- Keep upstream credits, copyright notices and the GPL-3.0 license. Separate does not mean uncredited.
- Do not reuse a version tag that already exists here. All the v1 tags are BirchWood's.
- Run `sh port/vita/tests/run_fork_identity_test.sh` after copying anything from upstream. It fails if his name, version,
  title ID or update address has come back.

## Updates

The game's **Check for updates** looks at this repository. Tag releases like `v2.0.0-beta.1` or `v2.0.0`.

Downloading inside the game is off until this fork has its own signing key. Until then the game names the new version and
the releases page. To turn it on, follow `port/vita/include/vita_update_key.h`.
