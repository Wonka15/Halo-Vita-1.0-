# Vita-only development roadmap

This is the active roadmap for the Wonka15 continuation. It covers the
PlayStation Vita port only. PC, Linux desktop, Android, and dedicated-server
targets are outside this fork's development scope.

## Project baseline

- Preserve the latest BirchWood-authored update saved so far: v1.1.3, on
  `sync/halo-ce-vita-v1.1.3`. This is the last BirchWood release/source
  snapshot currently preserved in this fork; it is not a claim that no later
  work exists elsewhere. See the [v1.1.3 archive record](experimental/UPSTREAM-V1.1.3-RELEASE-ARCHIVE.md).
- Treat that branch as a read-only reference unless a specific preservation
  correction is needed.
- Develop Vita-specific changes on `main`.
- Keep upstream attribution, GPL-3.0 licensing, and third-party notices.
- Do not include Halo game data or other proprietary assets.

## Already committed on main

These changes are present in the current `main` history, but have not yet
been confirmed by a successful VitaSDK build and real-device test:

1. **Game storage selection:** detect Halo installations on `ux0:`,
   `uma0:`, and `imc0:`, and keep the user's preferred storage choice
   separate from the resolved installation path.
2. **Shader cache location:** follow the selected game installation.
3. **Unavailable settings:** render unsupported choices as disabled in the
   relevant settings-menu style.

Desktop-side folder-selection tests and a workflow step were added. Their
results still need to be verified; do not describe the tests or build as
passing until a run confirms that.

## CI and build-system cleanup

The inherited `.github/workflows/build.yml` still contains Linux, Windows,
and Android jobs and is triggered manually or by version tags. It is not a
Vita VPK build pipeline. Do not treat a green run of that workflow as proof
that the Vita target builds. Replace or narrow it only after the VitaSDK
setup and required host dependencies have been verified, so CI does not
silently stop testing the existing folder-selection checks.

## Next milestones

### 1. Reproducible Vita build

- Install and pin a known VitaSDK/toolchain combination.
- Build the preserved v1.1.3 baseline.
- Build the current `main` branch.
- Record the exact commands, SDK version, compiler versions, and output
  artifact names.
- Produce `build/vita/halo.vpk` and verify the package can be installed.

### 2. Storage and installation validation

- Test `ux0:`, `uma0:`, and `imc0:` detection on supported hardware.
- Test zero, one, and multiple detected installations.
- Confirm saves, settings, logs, and user data remain in their intended
  locations and are not silently moved or deleted.
- Confirm the installer reports free space for the selected destination.

### 3. Graphics and performance

- Profile GXM rendering on real hardware.
- Measure frame time, memory use, shader compilation, and loading behavior.
- Prioritize reproducible fixes for heavy scenes, texture handling, and
  shader-cache reliability.
- Label Vita3K results separately from real Vita results.

### 4. Controls and usability

- Validate physical controls, touchscreen, and rear touch.
- Review settings labels, unavailable options, and safe defaults.
- Keep Vita-specific user documentation accurate.

### 5. Release readiness

- Run automated tests and a VitaSDK build.
- Test installation and a representative gameplay session on real hardware.
- Record known issues and compatibility notes.
- Publish a VPK only after the build and validation are complete.
- Do not assign version 1.1.0 until the release candidate has been validated.

## Branch policy

Keep the working model simple:

- `main`: active Vita-only development.
- `sync/halo-ce-vita-v1.1.3`: preserved latest BirchWood-authored update
  saved so far (v1.1.3), with its source provenance and original release
  reference.

Other inherited upstream branch references are not active development
branches for this fork. Do not delete them in bulk until their provenance and
whether they contain unique useful work have been checked.

## Status language

Use these terms consistently:

- **Committed:** present in Git history.
- **Build verified:** compiled successfully with the recorded Vita toolchain.
- **Emulator tested:** tested in Vita3K; not proof of hardware behavior.
- **Hardware tested:** tested on a physical PS Vita or PS TV.
- **Released:** a VPK has been published in this fork's Releases.
