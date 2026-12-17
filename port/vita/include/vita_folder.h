/*
VITA_FOLDER.H

The game's content folder on the Vita. Maps, game data and the shader cache
follow the selected card; player saves, settings, logs and env.txt stay in
the legacy ux0:data/haloce-vita location.

The choice is stored in VITA_FOLDER_CHOICE_FILE on ux0: (one word: auto,
ux0, uma0 or imc0). A sole recognized install always wins. If multiple
cards contain the game's files, the saved choice selects among those cards;
otherwise ux0 is preferred, then the first matching card. If none contains
recognized game files, ux0:data/haloce-vita is selected and startup reports
the missing map paths.

Nothing is moved or deleted. The choice logic has no Vita calls in it
(vita_folder.c; desktop test: port/vita/tests/vita_folder_test.c).
*/

#ifndef VITA_FOLDER_H
#define VITA_FOLDER_H

#include <stddef.h>

#define VITA_FOLDER_DEFAULT "ux0:data/haloce-vita"
/* the player's choice (the settings panel's Game folder row) */
#define VITA_FOLDER_CHOICE_FILE "ux0:data/haloce-vita-folder.txt"
/* the longest folder name ("imc0:data/haloce-vita" and a margin) */
#define VITA_FOLDER_SIZE 64

enum
{
	VITA_FOLDER_AUTO,
	VITA_FOLDER_UX0,
	VITA_FOLDER_UMA0,
	VITA_FOLDER_IMC0,
	VITA_FOLDER_CHOICES
};

/* the folder chosen (VITA_FOLDER_DEFAULT until vita_folder_start), no
trailing '/' */
const char *vita_folder(void);
/* its device, "uma0:" */
const char *vita_folder_device(void);
/* a file in it: "<folder>/<name>" into path; path */
char *vita_folder_path(char *path, size_t size, const char *name);
/* the folder used from now on (vita_folder_start's; a test's) */
void vita_folder_set(const char *folder);

/* the choice's word ("auto", "ux0", ...); a choice from one (case not
minded, a trailing ':' or white space allowed), -1 for none */
const char *vita_folder_choice_word(int choice);
int vita_folder_choice_parse(const char *text);
/* the folder of a device choice ("uma0:data/haloce-vita"); NULL for auto */
const char *vita_folder_of_choice(int choice);

/* whether path exists (a file or a folder) */
typedef int (*vita_folder_exists_function)(const char *path, void *context);

/* the choice made: choice (a VITA_FOLDER_* the player made, or AUTO) with
exists to look at the cards; the folder into folder, a line saying why into
why (either may be NULL). Returns the device choice the folder is
(VITA_FOLDER_UX0 ...) */
int vita_folder_choose(int choice, vita_folder_exists_function exists, void *context, char *folder, size_t folder_size,
	char *why, size_t why_size);

/* the player's choice as kept in VITA_FOLDER_CHOICE_FILE (AUTO when there
is none, or it says nothing taken) */
int vita_folder_choice_read(void);
/* kept: nonzero once written (AUTO removes the file) */
int vita_folder_choice_write(int choice);
/* whether the selected folder contains a recognized game ui.map */
int vita_folder_has_game_files(void);
/* whether the selected folder contains a recognized game ui.map */
int vita_folder_has_game_files(void);
/* the choice read, the cards looked at with stat, the folder set; why says
how (for halo.log) */
void vita_folder_start(char *why, size_t why_size);

#endif
