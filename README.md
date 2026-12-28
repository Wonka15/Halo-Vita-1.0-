# Halo: Combat Evolved — Vita Edition

**A PS Vita-only continuation maintained by [Wonka15](https://github.com/Wonka15).**

It installs as **Halo CE Wonka**, with its own version numbers from 2.0 and its own updates. It does not follow
BirchWood's releases. [How the two differ](docs/FORK_IDENTITY.md).

This fork preserves the work and attribution of the original Halo CE Vita
project, with BirchWoodGod's final v1.1.3 source retained as a reference
baseline. Development in this fork is focused exclusively on the PlayStation
Vita and PS TV.

> **Project status:** This is a source-code development project, not an
> official release. Do not assume a new VPK is available unless one is
> published in this repository's [Releases](https://github.com/Wonka15/Halo-Vita-1.0-/releases).

## Start here

| I want to… | Go to |
| --- | --- |
| Understand the project and repository structure | [Project guide](docs/INDEX.md) |
| See the active Vita-only priorities | [Vita development roadmap](docs/VITA_ROADMAP.md) |
| Build and test the Vita port | [Vita platform notes](port/vita/README.md) |
| Review inherited upstream milestones | [Upstream roadmap](ROADMAP.md) |
| Explore technical notes and investigations | [Research index](docs/INDEX.md#research-and-engineering-notes) |
| Understand credits, copyright, and legal boundaries | [Legal notice](LEGAL.md) · [License](LICENSE) |

## Project scope

This fork's supported development target is **PS Vita / PS TV**. Work is
focused on Vita hardware integration, GXM graphics, memory and storage
management, performance, controls, compatibility, installation, and VPK
packaging.

PC, Linux desktop, Android, and dedicated-server builds are outside this
fork's development scope. Their inherited source may remain in the repository
where it is part of the shared upstream codebase, but this fork does not
promise to maintain or release those targets.

## What this project is

Halo: Combat Evolved for PS Vita is a native port built from decompiled Xbox
game code. It is not an Xbox emulator: the game's code is compiled for the
Vita, while the graphics and platform layers adapt the original systems to
Vita hardware.

This fork continues that Vita work. Fork-specific changes should be clearly
identified, tested, and documented without removing the credit due to
BirchWoodGod and the other original authors and contributors.

## Repository map

| Path | Purpose |
| --- | --- |
| `source/`, `libs/` | Shared game code and supporting libraries inherited from upstream |
| `port/vita/host/` | Vita runtime, startup, GXM renderer integration, controls, and settings |
| `port/vita/platform/` | Vita graphics/platform implementation |
| `port/vita/include/` | Interfaces shared by Vita components |
| `port/` | Inherited platform code; only the Vita target is in scope here |
| `tools/`, `config/` | Build, packaging, and project tooling |
| `docs/` | Guides, project policy, and technical documentation |
| `research/` | Working investigations and analysis |
| `docs/VITA_ROADMAP.md` | Active roadmap for this Vita-only fork |
| `ROADMAP.md` | Historical/inherited upstream roadmap; not the active fork plan |

For a guided explanation of the code, begin with the [project documentation
index](docs/INDEX.md).

## Source preservation and branches

- `main` is the active Vita-only development line.
- `sync/halo-ce-vita-v1.1.3` preserves the latest BirchWood-authored update
  we have saved so far: v1.1.3. This is the last BirchWood release/source
  snapshot currently preserved in this fork, not a claim that no later work
  may exist elsewhere. The branch is for preservation and comparison, not
  the normal development target. See the [v1.1.3 archive record](https://github.com/Wonka15/Halo-Vita-1.0-/blob/sync/halo-ce-vita-v1.1.3/docs/experimental/UPSTREAM-V1.1.3-RELEASE-ARCHIVE.md).

The original v1.1.3 VPK is still hosted by the upstream release; the
preservation branch currently records its provenance and checksum, not the
binary itself. A rebuilt VPK is a separate artifact and should be labelled as
a rebuild, not represented as the original release.

## Building

Use the maintained instructions in [port/vita/README.md](port/vita/README.md).
The expected Vita output is `build/vita/halo.vpk`. A successful source commit
does not mean a VPK has been built: build status and hardware-test status
must be recorded separately.

## Game data

The repository does not include Halo game data. Users must supply their own
lawfully obtained game files. Do not upload or redistribute proprietary game
assets.

## Credits and licensing

This fork builds on BirchWoodGod's Vita port and the wider Halo
decompilation and homebrew communities. See the inherited credits and
attribution in [the reference guide](docs/UPSTREAM_README.md), along with
[LEGAL.md](LEGAL.md).

The repository carries **GNU GPL v3**. Preserve the applicable license text,
copyright notices, and third-party license requirements in any
redistribution. Clearly identify fork-specific changes so they are not
mistaken for upstream work.

## Development practice

Before changing engine code:

1. Identify the Vita component and trace its callers.
2. Record current behavior and a reproducible test case.
3. Make focused changes rather than replacing a subsystem wholesale.
4. Run relevant automated tests and a VitaSDK build.
5. Test on a physical Vita where practical; label Vita3K-only results.
6. Record measured results and keep upstream attribution intact.

Do not claim a performance improvement, successful build, or release without
the corresponding verification.
