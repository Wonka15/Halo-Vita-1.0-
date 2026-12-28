/*
VITA_UPDATE_KEY.H

The Ed25519 public key whose signature an update must carry
(vita_update_verify.h) before the game keeps it for VitaShell. Only its
owner's private key, kept offline, signs a release (tools/release/README.md).

This fork has no key of its own yet: HALO_UPDATE_PUBLIC_KEY is 64 zeros, so
the game says when a newer version is out and names the releases page, but
downloads nothing. To turn downloads on, make a key with
tools/release/make_update_key.py, put its public half below, and keep the
private half offline (never in git, never in CI).

HALO_RELEASE_PUBLIC_KEY is BirchWood's, made on Oct 11 2026. It stays: it
checks the tester list and the crossplay version table, which are still his.
It must not be used for this fork's updates, or only he could sign them.

(test builds give HALO_UPDATE_PUBLIC_KEY on the command line instead: the
tests a throwaway key made at test time, configure.py --vita-update-key a
hardware test's; never a release.)
*/

#ifndef VITA_UPDATE_KEY_H
#define VITA_UPDATE_KEY_H

/* (the owner's key itself, whatever a test build gives: what the signed
tester list is checked with, port/linux/src/tester_list.h, which a test
build replaces only by its own switch, HALO_TESTERS_TEST_KEY) */
#define HALO_RELEASE_PUBLIC_KEY "65b2979d2f239b9530c649a4761e99f8ebbc2fd39a45e246f694d9950f16f537"

#ifndef HALO_UPDATE_PUBLIC_KEY
#define HALO_UPDATE_PUBLIC_KEY "0000000000000000000000000000000000000000000000000000000000000000"
#endif

#endif
