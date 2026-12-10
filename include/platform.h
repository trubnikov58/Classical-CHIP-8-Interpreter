#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>

struct platform;

void platform_destroy(struct platform **pl);
struct platform *platform_create(const char *title, int width, int height,
				 int scale);
bool platform_poll_events(struct platform *pl);
void platform_render(struct platform *pl, const bool *pixels);

#endif