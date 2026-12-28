#!/bin/sh
# Builds and runs the test of a level script's cheat ending with its level
# (source/game/script_cheat.h; script_cheat_test.c), and checks the game
# still calls it at each of the four places. No SDK and no Halo files.
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
out=${TMPDIR:-/tmp}/script_cheat_test.$$
. "$here/test_out.sh"
test_out_begin "$out"
mkdir -p "$out"
trap 'test_out_done $?' EXIT
${CC:-cc} -g -O1 -Wall -Wextra -fsanitize=address,undefined "$here/script_cheat_test.c" -o "$out/script_cheat_test"
"$out/script_cheat_test"
called() {
	grep -q "$2" "$root/$1" || { echo "FAIL $1 no longer calls $2"; exit 1; }
	echo "PASS $1 calls $2"
}
called source/hs/hs_runtime.c cheats_deathless_player_set
called "source/saved games/game_state.c" cheats_checkpoint_saved
called "source/saved games/game_state.c" cheats_checkpoint_reverted
called source/game/cheats.c script_cheat_leave_level
