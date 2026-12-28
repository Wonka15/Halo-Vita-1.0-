/*
SCRIPT_CHEAT_TEST.C

A player who cannot die, levels after The Silent Cartographer (b30): its
scripts turn cheat_deathless_player on around cutscenes, and nothing turned
it off again when the level ended there, or when skipping the cutscene
jumped past the script that would (source/game/script_cheat.h, cheats.c).
Plays those orders of events against the game's own code. No Halo files.
*/

#include <stdio.h>

#include "../../../source/game/script_cheat.h"

static int failures;
static struct script_cheat state;
static unsigned char deathless;

static void check(int passed, char const *what)
{
	printf("%s %s\n", passed ? "PASS" : "FAIL", what);
	failures += !passed;
}

static void fresh_game(void)
{
	static struct script_cheat const none;

	state = none;
	deathless = 0;
}

/* (what hs_evaluate_set, game_state_save, game_state_revert and
game_dispose_from_old_map have cheats.c do) */
static void set(unsigned char value, int by_script)
{
	unsigned char old = deathless;

	deathless = value;
	script_cheat_set(&state, old, by_script);
}
static void script_sets(unsigned char value) { set(value, 1); }
static void console_sets(unsigned char value) { set(value, 0); }
static void checkpoint(void) { script_cheat_checkpoint(&state, deathless); }
static void revert(void) { deathless = script_cheat_revert(&state, deathless); }
static void leave_level(void) { deathless = script_cheat_leave_level(&state, deathless); }

int main(void)
{
	fresh_game();
	script_sets(1);
	check(deathless == 1, "the cutscene still protects the player while it plays");
	leave_level();
	check(deathless == 0, "a level that ends in its cutscene: the next level's player can die");
	checkpoint();
	revert();
	check(deathless == 0, "the next level's checkpoints do not bring it back");

	fresh_game();
	checkpoint();
	script_sets(1);
	revert();
	check(deathless == 0, "a cutscene skipped to before the cheat: the player can die");

	fresh_game();
	script_sets(1);
	checkpoint();
	revert();
	check(deathless == 1, "a checkpoint inside the protected part keeps the protection");
	script_sets(0);
	check(deathless == 0, "and the script still ends it");
	revert();
	check(deathless == 1, "going back into the protected part protects again");
	leave_level();
	check(deathless == 0, "until the level is left");

	fresh_game();
	script_sets(1);
	script_sets(0);
	leave_level();
	check(deathless == 0, "a cutscene that ends normally");

	fresh_game();
	console_sets(1);
	leave_level();
	check(deathless == 1, "the player's own cheat lasts across levels");
	checkpoint();
	script_sets(1);
	script_sets(0);
	leave_level();
	check(deathless == 1, "and comes back after a level whose script turned it off");

	fresh_game();
	script_sets(1);
	checkpoint();
	console_sets(0);
	revert();
	check(deathless == 0, "the player's own off is not undone by a checkpoint");
	leave_level();
	check(deathless == 0, "nor by leaving the level");

	printf("%d failures\n", failures);
	return failures != 0;
}
