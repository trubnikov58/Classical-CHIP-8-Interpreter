#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>
#include <stdbool.h>

#define CHIP8_MEMORY_SIZE 4096

#define CHIP8_REGISTERS_COUNT 16

#define CHIP8_STACK_SIZE 16
#define CHIP8_FONT_SIZE 80

#define CHIP8_DISPLAY_WIDTH 64
#define CHIP8_DISPLAY_HEIGHT 32

#define CHIP8_KEYBOARD_KEYS_COUNT 16

#define CHIP8_PROGRAM_START_ADDRESS 0x200
#define CHIP8_FONT_START_ADDRESS 0x050

struct chip8_vm {
	uint8_t memory[CHIP8_MEMORY_SIZE];
	uint8_t registers_V[CHIP8_REGISTERS_COUNT];
	uint16_t register_I;
	uint16_t register_PC;

	uint16_t stack[CHIP8_STACK_SIZE];
	uint8_t stack_pointer;

	uint8_t delay_timer;
	uint8_t sound_timer;

	bool display[CHIP8_DISPLAY_WIDTH * CHIP8_DISPLAY_HEIGHT];
	bool redraw_flag;

	bool keypad[CHIP8_KEYBOARD_KEYS_COUNT];

	uint16_t last_opcode;
	uint16_t last_pc;
};

enum chip8_status {
	CHIP8_OK = 0,
	CHIP8_STACK_OVERFLOW,
	CHIP8_STACK_UNDERFLOW,
	CHIP8_PC_OUT_OF_BOUNDS,
	CHIP8_UNKNOWN_OPCODE,
	CHIP8_MEMORY_OUT_OF_BOUNDS
};

void chip8_init(struct chip8_vm *vm);
bool chip8_load_rom(struct chip8_vm *vm, const char *rom_path);
void chip8_update_timers(struct chip8_vm *vm);
enum chip8_status chip8_step(struct chip8_vm *vm);

const char *chip8_status_str(enum chip8_status status);

#endif