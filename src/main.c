#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "platform.h"
#include "chip8.h"

#define WINDOW_TITLE "Classical CHIP-8 Interpreter"

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr,
			"Incorrect parameters. Format: %s <rom "
			"path>\n",
			(argc > 0 && argv[0]) ? argv[0] : "./chip8");
		return EXIT_FAILURE;
	}

	struct chip8_vm vm;
	chip8_init(&vm);
	if (!chip8_load_rom(&vm, argv[1])) {
		return EXIT_FAILURE;
	}
	printf("successfully loaded!\n");

	struct platform *pl = platform_create(WINDOW_TITLE, CHIP8_DISPLAY_WIDTH,
					      CHIP8_DISPLAY_HEIGHT, 10);
	if (!pl) {
		return EXIT_FAILURE;
	}

	bool running = true;

	while (running) {
		if (!platform_poll_events(pl)) {
			running = false;
		}
		platform_render(pl, vm.display);
	}

	platform_destroy(&pl);
	return EXIT_SUCCESS;
}