#include <SDL.h>

#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include <stdint.h>

#include "platform.h"

struct platform {
	SDL_Window *window;
	SDL_Renderer *renderer;
	int width;
	int height;
	int scale;
	Uint64 ticks_frequency;
	Uint64 start_ticks;
};

void platform_destroy(struct platform **pl)
{
	if (!pl || !*pl) {
		return;
	}

	if ((*pl)->renderer) {
		SDL_DestroyRenderer((*pl)->renderer);
	}
	if ((*pl)->window) {
		SDL_DestroyWindow((*pl)->window);
	}
	free(*pl);
	*pl = NULL;
	SDL_Quit();
}

struct platform *platform_create(const char *title, int width, int height,
				 int scale)
{
	if (!title || title[0] == '\0') {
		fprintf(stderr, "error: invalid platform title\n");
		return NULL;
	}
	if (width <= 0 || height <= 0 || scale <= 0 ||
	    width > INT_MAX / scale || height > INT_MAX / scale ||
	    width > INT_MAX / height) {
		fprintf(stderr, "error: invalid platform resolution\n");
		return NULL;
	}

	struct platform *pl = calloc(1, sizeof(struct platform));
	if (!pl) {
		fprintf(stderr, "fatal: can not create the SDL platform\n");
		return NULL;
	}

	SDL_SetMainReady();
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		fprintf(stderr,
			"fatal: can not initialise the SDL. SDL ERROR: %s\n",
			SDL_GetError());
		platform_destroy(&pl);
		return NULL;
	}

	pl->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED,
				      SDL_WINDOWPOS_CENTERED, width * scale,
				      height * scale, SDL_WINDOW_SHOWN);
	if (!pl->window) {
		fprintf(stderr,
			"fatal: can not create the window. SDL ERROR: %s\n",
			SDL_GetError());
		platform_destroy(&pl);
		return NULL;
	}

	pl->renderer =
		SDL_CreateRenderer(pl->window, -1, SDL_RENDERER_ACCELERATED);

	if (!pl->renderer) {
		fprintf(stderr,
			"fatal: can not create the renderer. SDL ERROR: %s\n",
			SDL_GetError());
		platform_destroy(&pl);
		return NULL;
	}

	pl->height = height;
	pl->width = width;
	pl->scale = scale;

	pl->ticks_frequency = SDL_GetPerformanceFrequency();
	if (pl->ticks_frequency == 0) {
		fprintf(stderr,
			"fatal: impossible to launch platform. timer error\n");
		platform_destroy(&pl);
		return NULL;
	}
	pl->start_ticks = SDL_GetPerformanceCounter();

	return pl;
}

bool platform_poll_events(struct platform *pl)
{
	assert(pl != NULL);
	(void)pl;

	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
		case SDL_QUIT:
			return false;
		case SDL_KEYDOWN:
			if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
				return false;
			}
			break;
		default:
			break;
		}
	}
	return true;
}

void platform_render(struct platform *pl, const bool *pixels)
{
	assert(pl != NULL && pixels != NULL);

	SDL_SetRenderDrawColor(pl->renderer, 0, 0, 0, 255);
	SDL_RenderClear(pl->renderer);

	SDL_SetRenderDrawColor(pl->renderer, 255, 255, 255, 255);
	for (int y = 0; y < pl->height; y++) {
		int row_start = y * pl->width;
		for (int x = 0; x < pl->width; x++) {
			if (pixels[row_start + x]) {
				SDL_Rect rect = {x * pl->scale, y * pl->scale,
						 pl->scale, pl->scale};
				SDL_RenderFillRect(pl->renderer, &rect);
			}
		}
	}
	SDL_RenderPresent(pl->renderer);
}

uint64_t platform_get_time_mcs(struct platform *pl)
{
	assert(pl != NULL);
	Uint64 ticks_now = SDL_GetPerformanceCounter();
	Uint64 delta_ticks = ticks_now - pl->start_ticks;
	return ((delta_ticks / pl->ticks_frequency) *
		PLATFORM_MICROSECONDS_PER_SECOND) +
	       ((delta_ticks % pl->ticks_frequency) *
		PLATFORM_MICROSECONDS_PER_SECOND) /
		       pl->ticks_frequency;
}

void platform_sleep_ms(uint32_t ms)
{
	SDL_Delay(ms);
}