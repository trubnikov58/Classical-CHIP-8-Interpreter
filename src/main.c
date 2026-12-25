#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include "platform.h"
#include "chip8.h"

#define WINDOW_TITLE "Classical CHIP-8 Interpreter"
#define CPU_FREQUENCY 700
#define DISPLAY_FREQUENCY 60
#define MICROSECONDS_DELTA_LIMIT 250000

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

	const uint64_t cpu_frame_mcs =
		PLATFORM_MICROSECONDS_PER_SECOND / CPU_FREQUENCY;
	const uint64_t display_frame_mcs =
		PLATFORM_MICROSECONDS_PER_SECOND / DISPLAY_FREQUENCY;
	uint64_t cpu_time_integral = 0;
	uint64_t display_time_integral = 0;
	uint64_t prev_time = platform_get_time_mcs(pl);

	int exit_code = EXIT_SUCCESS;
	while (running) {
		if (!platform_poll_events(pl)) {
			running = false;
			break;
		}

		uint64_t current_time = platform_get_time_mcs(pl);
		uint64_t delta_time = current_time - prev_time;
		if (delta_time > MICROSECONDS_DELTA_LIMIT) {
			delta_time = MICROSECONDS_DELTA_LIMIT;
		}
		cpu_time_integral += delta_time;
		display_time_integral += delta_time;
		prev_time = current_time;

		// frequency = 700 Hz
		while (cpu_time_integral >= cpu_frame_mcs) {
			cpu_time_integral -= cpu_frame_mcs;
			enum chip8_status step_status = chip8_step(&vm);

			if (step_status != CHIP8_OK) {
				if (step_status == CHIP8_PC_OUT_OF_BOUNDS) {
					fprintf(stderr,
						"error: %s, address: 0x%03X\n",
						chip8_status_str(step_status),
						vm.last_pc);
				} else {
					fprintf(stderr,
						"error: %s, opcode: 0x%04X, "
						"address: "
						"0x%03X\n",
						chip8_status_str(step_status),
						vm.last_opcode, vm.last_pc);
				}
				running = false;
				exit_code = EXIT_FAILURE;
				break;
			}
		}
		if (!running) {
			break;
		}

		// frequency = 60 Hz
		bool need_render = false;
		while (display_time_integral >= display_frame_mcs) {
			chip8_update_timers(&vm);
			need_render = true;
			display_time_integral -= display_frame_mcs;
		}
		if (need_render) {
			platform_render(pl, vm.display);
		}
		platform_sleep_ms(1);
	}

	platform_destroy(&pl);
	return exit_code;
}