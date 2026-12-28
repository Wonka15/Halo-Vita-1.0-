/*
SCRIPT_CHEAT.H

port: a cheat switch that a level's scripts have changed, and how it is put
right again. b30 (The Silent Cartographer) turns cheat_deathless_player on
around its cutscenes. The cheats are plain globals: no map load cleared them
and no saved state held them, so a level that ended with the switch on, or a
skipped cutscene that jumped past the script turning it off, left the player
unable to die in every level after it, until the game was closed.

The rules here:
- what a script sets lasts as long as its level: leaving the level (the next
  one, a restart, the main menu) puts back what was there before;
- a checkpoint remembers it, and going back to the checkpoint (a skipped
  cutscene is one) brings back what it was then;
- what the player sets in the console is the player's: it is never undone.

No engine calls, so port/vita/tests/script_cheat_test.c runs this same code
on any computer. cheats.c is its only user in the game.
*/

#ifndef __SCRIPT_CHEAT_H
#define __SCRIPT_CHEAT_H

struct script_cheat_state
{
	unsigned char by_script; /* a script of this level has set the switch */
	unsigned char before; /* what it was before the first script did */
};

struct script_cheat
{
	struct script_cheat_state now;
	struct script_cheat_state saved; /* as of the last checkpoint */
	unsigned char saved_value;
};

/* the switch has been set, from old_value: by a level's script, or not */
static void script_cheat_set(struct script_cheat *state, unsigned char old_value, int by_script)
{
	if (!by_script)
	{
		/* the player's own choice: nothing to undo, at a checkpoint either */
		state->now.by_script = 0;
		state->saved.by_script = 0;
	}
	else if (!state->now.by_script)
	{
		state->now.by_script = 1;
		state->now.before = old_value;
	}
}

static void script_cheat_checkpoint(struct script_cheat *state, unsigned char value)
{
	state->saved = state->now;
	state->saved_value = value;
}

/* what the switch is to be after going back to the checkpoint */
static unsigned char script_cheat_revert(struct script_cheat *state, unsigned char value)
{
	if (state->saved.by_script)
		value = state->saved_value;
	else if (state->now.by_script)
		value = state->now.before;
	state->now = state->saved;

	return value;
}

/* what the switch is to be once the level is left */
static unsigned char script_cheat_leave_level(struct script_cheat *state, unsigned char value)
{
	if (state->now.by_script)
		value = state->now.before;
	state->now.by_script = 0;
	state->saved.by_script = 0;

	return value;
}

#endif /* __SCRIPT_CHEAT_H */
