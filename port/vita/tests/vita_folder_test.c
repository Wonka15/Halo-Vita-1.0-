/*
VITA_FOLDER_TEST.C
Desktop tests for content-folder selection. A sole install wins, multiple
installs honor the saved preference, and no install falls back to ux0:.
Saves and settings are outside this module and are never moved.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "vita_folder.h"
static int failures, checks;
#define CHECK(condition, ...) do { checks++; if (!(condition)) { failures++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static int listed(const char *path, void *context)
{
	const char *const *paths = context;
	for (; *paths; paths++) if (!strcmp(*paths, path)) return 1;
	return 0;
}
static void expect(const char *name, int choice, const char *const *paths, const char *wanted, const char *reason)
{
	char folder[VITA_FOLDER_SIZE] = "", why[256] = "";
	int selected = vita_folder_choose(choice, listed, (void *)paths, folder, sizeof(folder), why, sizeof(why));
	CHECK(!strcmp(folder, wanted), "%s: selected %s, wanted %s (%s)", name, folder, wanted, why);
	CHECK(!strcmp(vita_folder_of_choice(selected), wanted), "%s: returned choice %d does not match %s", name, selected, wanted);
	CHECK(!reason || strstr(why, reason), "%s: reason '%s' lacks '%s'", name, why, reason);
}
static void choice_logic(void)
{
	static const char *const none[] = { "ux0:", "ux0:data", "uma0:", "imc0:", NULL };
	static const char *const ux0[] = { "ux0:data/haloce-vita/maps/ui.map", NULL };
	static const char *const uma0[] = { "uma0:data/haloce-vita/maps/ui.map", NULL };
	static const char *const imc0[] = { "imc0:data/haloce-vita/mcc/halo1/maps/ui.map", NULL };
	static const char *const both[] = { "ux0:data/haloce-vita/maps/ui.map", "uma0:data/haloce-vita/maps/ui.map", NULL };
	static const char *const uma_imc[] = { "uma0:data/haloce-vita/maps/ui.map", "imc0:data/haloce-vita/data/mcc/halo1/maps/ui.map", NULL };
	static const char *const empty[] = { "ux0:data/haloce-vita", "uma0:data/haloce-vita", "imc0:data/haloce-vita", NULL };
	expect("no install", VITA_FOLDER_AUTO, none, "ux0:data/haloce-vita", "falling back to ux0");
	expect("only ux0 overrides saved uma0", VITA_FOLDER_UMA0, ux0, "ux0:data/haloce-vita", "only install");
	expect("only uma0 overrides saved ux0", VITA_FOLDER_UX0, uma0, "uma0:data/haloce-vita", "only install");
	expect("multiple default to ux0", VITA_FOLDER_AUTO, both, "ux0:data/haloce-vita", "multiple installs");
	expect("multiple honor uma0", VITA_FOLDER_UMA0, both, "uma0:data/haloce-vita", "saved preference");
	expect("stale choice uses first installed", VITA_FOLDER_IMC0, both, "ux0:data/haloce-vita", "multiple installs");
	expect("multiple uma0 and imc0 honor imc0", VITA_FOLDER_IMC0, uma_imc, "imc0:data/haloce-vita", "saved preference");
	expect("MCC path on imc0", VITA_FOLDER_AUTO, imc0, "imc0:data/haloce-vita", "only install");
	expect("empty folders are not installs", VITA_FOLDER_UMA0, empty, "ux0:data/haloce-vita", "falling back");
}
static void make_dir(const char *path)
{
	char part[256];
	const char *slash;
	for (slash = strchr(path, '/'); slash; slash = strchr(slash + 1, '/')) {
		snprintf(part, sizeof(part), "%.*s", (int)(slash - path), path);
		mkdir(part, 0777);
	}
	mkdir(path, 0777);
}
static void touch_file(const char *path)
{
	FILE *file = fopen(path, "w");
	if (file) fclose(file);
}
static int exists(const char *path)
{
	struct stat status;
	return stat(path, &status) == 0;
}
static void on_disk(void)
{
	char why[256];
	make_dir("ux0:data");
	make_dir("uma0:data/haloce-vita/maps");
	touch_file("uma0:data/haloce-vita/maps/ui.map");
	CHECK(vita_folder_choice_read() == VITA_FOLDER_AUTO, "missing choice defaults to auto");
	vita_folder_start(why, sizeof(why));
	CHECK(!strcmp(vita_folder(), "uma0:data/haloce-vita"), "sole uma0 install selected: %s (%s)", vita_folder(), why);
	CHECK(vita_folder_has_game_files(), "selected folder reports game files");
	CHECK(vita_folder_choice_write(VITA_FOLDER_UX0), "write ux0 preference");
	vita_folder_start(why, sizeof(why));
	CHECK(!strcmp(vita_folder(), "uma0:data/haloce-vita"), "sole install wins over saved ux0");
	make_dir("ux0:data/haloce-vita/maps");
	touch_file("ux0:data/haloce-vita/maps/ui.map");
	CHECK(vita_folder_choice_write(VITA_FOLDER_UMA0), "write uma0 preference");
	vita_folder_start(why, sizeof(why));
	CHECK(!strcmp(vita_folder(), "uma0:data/haloce-vita"), "multiple installs honor uma0");
	CHECK(exists("ux0:data/haloce-vita/maps/ui.map"), "ux0 game files remain untouched");
	CHECK(exists("uma0:data/haloce-vita/maps/ui.map"), "uma0 game files remain untouched");
	CHECK(vita_folder_choice_write(VITA_FOLDER_IMC0), "write stale imc0 preference");
	vita_folder_start(why, sizeof(why));
	CHECK(!strcmp(vita_folder(), "ux0:data/haloce-vita"), "stale preference falls back to ux0");
	CHECK(strstr(why, "multiple installs") != NULL, "multiple-install choice logged");
	remove("ux0:data/haloce-vita/maps/ui.map");
	remove("uma0:data/haloce-vita/maps/ui.map");
	CHECK(vita_folder_choice_write(VITA_FOLDER_AUTO), "write auto preference");
	vita_folder_start(why, sizeof(why));
	CHECK(!strcmp(vita_folder(), "ux0:data/haloce-vita"), "no installs fall back to ux0");
	CHECK(!vita_folder_has_game_files(), "fallback reports missing game files");
	CHECK(strstr(why, "falling back to ux0") != NULL, "fallback reason says ux0");
	CHECK(exists("ux0:data/haloce-vita"), "fallback creates ux0 content folder");
	CHECK(!exists(VITA_FOLDER_CHOICE_FILE), "auto preference removes preference file");
}
int main(void)
{
	choice_logic();
	on_disk();
	printf("%s: %d checks, %d failed\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
