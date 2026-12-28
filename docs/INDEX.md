# Project documentation index

A short map of the documentation in this repository. The root
[README](../README.md) is the project landing page; this page is the directory
for deeper material. This fork's active development scope is PS Vita / PS TV
only.

## Project direction

- [How this fork stays separate](FORK_IDENTITY.md) — name, title ID, versions, updates,
  what is still shared with BirchWood's build, and the rule against merging his releases.
- [Vita-only roadmap](VITA_ROADMAP.md) — active priorities, current committed
  work, validation status, release gates, and branch policy.
- [Vita platform notes](../port/vita/README.md) — Vita architecture, build
  details, runtime behavior, and testing.
- [Inherited upstream roadmap](../ROADMAP.md) — historical upstream milestones;
  use the Vita-only roadmap for this fork's current plans.
- [Legal notice](../LEGAL.md) — project purpose, game-data boundaries, and
  intellectual-property notice.
- [License](../LICENSE) — GNU GPL v3 currently used by this repository.
- [Inherited README snapshot](UPSTREAM_README.md) — long-form upstream guide
  preserved for reference. Check release links and version-specific
  instructions against the relevant release before relying on them.

## Technical guides

The [Engine guide](ENGINE_GUIDE.md) is the beginner-friendly source map.
It uses a consistent color key:

| Color | Category | Start here |
| --- | --- | --- |
| 🔵 Blue | Graphics and rendering | `d3d8_gxm.c`, `vita_gxm.c`, `vita_gxm.h` |
| 🟣 Purple | Shaders and visual effects | `nv2a_vsh_cg.c`, `nv2a_psh_cg.c`, `vita_shader_cache.c` |
| 🟢 Green | Memory, textures, and assets | `vita_textures.c`, `vgxm_memory.h`, `vita_memory_watch.c` |
| 🟠 Orange | CPU and performance | `vita_cpu.c`, `vita_clocks.c`, `dynamic_resolution.c` |
| 🔷 Teal | Input, audio, and networking | `vita_controls.c`, `vita_input.c`, `vita_net.c` |
| ⚪ Gray | Build, testing, and reference | Vita platform README, roadmap, legal and license files |

- [Engine guide](ENGINE_GUIDE.md) — how the major Vita systems fit together.
- [Vita platform notes](../port/vita/README.md) — build, runtime, controls,
  graphics, and test details.

## Research and engineering notes

The `docs/` and `research/` directories contain detailed investigations,
test notes, comparison material, and working records. They are kept separate
from the main landing page so readers can start with the high-level
documentation and open specialist notes only when needed.

Useful entry points include:

- [Custom Edition cache notes](custom_edition_caches.md)
- [Crossplay notes](crossplay.md)
- [Matching methodology](matching_methodology.md)
- [Common constants](common_constants.md)
- [Assertions](assertions.md)
- [Campaign invincibility investigation](research/CAMPAIGN-INVINCIBILITY-INVESTIGATION.md) — numbered 1.1–1.4 checkpoints for comparing v1.1.3 with the Vita main branch.

Some notes describe inherited or experimental work outside this fork's
active Vita-only scope. Treat conclusions as provisional unless the document
records a reproducible verification and its current status.

## Suggested reading order

1. Read the root README.
2. Read the [Vita-only roadmap](VITA_ROADMAP.md).
3. Read the [color-coded engine guide](ENGINE_GUIDE.md).
4. Read the Vita platform README.
5. Open source files from one technical category at a time.
6. Use research notes for deeper investigations.
