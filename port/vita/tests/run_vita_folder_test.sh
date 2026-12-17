#!/bin/sh
# Desktop test of the Vita content-folder selection rules with sanitizers.
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
out=/tmp/vita_folder_test.$$
. "$here/test_out.sh"
test_out_begin "$out"
mkdir -p "$out/run"
cc=gcc
$cc -g -O1 -Wall -Wextra -fsanitize=address,undefined -fno-sanitize-recover=all -D_GNU_SOURCE \
	-I"$root/port/vita/include" "$here/vita_folder_test.c" "$root/port/vita/host/vita_folder.c" -o "$out/vita_folder_test"
status=0
(cd "$out/run" && ../vita_folder_test) || status=$?
test_out_done $status
exit $status
