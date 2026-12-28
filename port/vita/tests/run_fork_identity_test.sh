#!/bin/sh
# Fails if this fork's identity has gone back to upstream's, as a careless
# merge or copy would do (docs/FORK_IDENTITY.md). No SDK and no Halo files.
root=$(cd "$(dirname "$0")/../../.." && pwd)
status=0
check() {
	if eval "$2"; then echo "PASS $1"; else echo "FAIL $1"; status=1; fi
}
version_file=$root/port/vita/include/vita_version.h
define() { sed -n "s/^#define $1 \"\(.*\)\"\$/\1/p" "$version_file" | head -1; }
major=$(define HALO_VITA_VERSION | cut -d. -f1)
title=$(define HALO_VITA_TITLE_ID)

check "the version is this fork's own line, 2.0 or later" '[ "${major:-0}" -ge 2 ]'
check "the name is not upstream's" '[ -n "$(define HALO_VITA_EDITION)" ] && [ "$(define HALO_VITA_EDITION)" != "Halo CE" ]'
check "the title ID is 9 characters and not upstream's" '[ ${#title} = 9 ] && [ "$title" != HCEV00001 ]'
check "the VPK is built with them" 'grep -q "HALO_VITA_TITLE_ID" "$root/tools/vita_build.py" && grep -q "HALO_VITA_EDITION" "$root/tools/vita_build.py"'
check "the update check asks this repository" 'grep -q "define UPDATE_REPOSITORY \"Wonka15/" "$root/port/linux/src/update_check.h"'
check "the update download is from this repository" 'grep -q "define UPDATE_DOWNLOAD_BASE \"https://github.com/Wonka15/" "$root/port/vita/include/vita_update_verify.h"'
check "updates are not checked with upstream's key" '! grep -q "define HALO_UPDATE_PUBLIC_KEY HALO_RELEASE_PUBLIC_KEY" "$root/port/vita/include/vita_update_key.h"'
check "the shader cache has its own folder" 'grep -q "define SHADER_NAME \"shaders-wonka\"" "$root/port/vita/host/vita_gxm.c"'
exit $status
