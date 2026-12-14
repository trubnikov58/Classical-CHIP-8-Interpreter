#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>
#include <stdint.h>

#define PLATFORM_MICROSECONDS_PER_SECOND 1000000ULL
struct platform;

void platform_destroy(struct platform **pl);
struct platform *platform_create(const char *title, int width, int height,
				 int scale);
bool platform_poll_events(struct platform *pl);
void platform_render(struct platform *pl, const bool *pixels);

uint64_t platform_get_time_mcs(struct platform *pl);
void platform_sleep_ms(uint32_t ms);

#endif