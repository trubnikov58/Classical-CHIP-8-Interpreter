#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <SDL.h>

#include "chip8.h"

#define WINDOW_TITLE "Classical CHIP-8 Interpreter"
#define SCREEN_WIDTH 960
#define SCREEN_HEIGHT 480

struct screen {
	SDL_Window *window;
	SDL_Renderer *renderer;
};

void screen_destroy(struct screen *screen)
{
	if (!screen) {
		return;
	}
	if (screen->renderer) {
		SDL_DestroyRenderer(screen->renderer);
		screen->renderer = NULL;
	}
	if (screen->window) {
		SDL_DestroyWindow(screen->window);
		screen->window = NULL;
	}
	SDL_Quit();
}

bool screen_initialize(struct screen *screen)
{
	if (!screen) {
		return false;
	}

	screen->renderer = NULL;
	screen->window = NULL;

	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		fprintf(stderr, "error initializing SDL: %s\n", SDL_GetError());
		return false;
	}

	screen->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
					  SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
					  SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	if (!screen->window) {
		fprintf(stderr, "error creating window: %s\n", SDL_GetError());
		screen_destroy(screen);
		return false;
	}

	screen->renderer = SDL_CreateRenderer(
		screen->window, -1,
		SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

	if (!screen->renderer) {
		fprintf(stderr, "error creating renderer: %s\n",
			SDL_GetError());
		screen_destroy(screen);
		return false;
	}

	return true;
}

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

	bool running = true;

	struct screen screen = {NULL, NULL};
	if (!screen_initialize(&screen)) {
		return EXIT_FAILURE;
	}
	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_QUIT:
				running = false;
				break;
			case SDL_KEYDOWN:
				if (event.key.keysym.scancode ==
				    SDL_SCANCODE_ESCAPE) {
					running = false;
				}
				break;
			default:
				break;
			}
		}
		SDL_SetRenderDrawColor(screen.renderer, 0, 0, 0, 255);
		SDL_RenderClear(screen.renderer);
		SDL_RenderPresent(screen.renderer);
	}
	screen_destroy(&screen);
	return EXIT_SUCCESS;
}