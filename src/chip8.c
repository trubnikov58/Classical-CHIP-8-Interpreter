#include "chip8.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <assert.h>

static const uint8_t font[CHIP8_FONT_SIZE] = {
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void chip8_init(struct chip8_vm *vm)
{
	if (!vm) {
		return;
	}

	memset(vm, 0, sizeof(*vm));
	vm->register_PC = CHIP8_PROGRAM_START_ADDRESS;
	memcpy(vm->memory + CHIP8_FONT_START_ADDRESS, font, sizeof(font));
}

bool chip8_load_rom(struct chip8_vm *vm, const char *rom_path)
{
	FILE *rom;
	long rom_size;
	size_t rom_bytes_read;

	if (!vm || !rom_path) {
		fprintf(stderr, "error: empty vm or .ROM path\n");
		return false;
	}
	rom = fopen(rom_path, "rb");

	if (!rom) {
		fprintf(stderr, "error: failed to open '%s': %s\n", rom_path,
			strerror(errno));
		return false;
	}

	if (fseek(rom, 0, SEEK_END) != 0) {
		fprintf(stderr, "error: cannot calculate .ROM size\n");
		fclose(rom);
		return false;
	}

	rom_size = ftell(rom);

	if (rom_size > (CHIP8_MEMORY_SIZE - CHIP8_PROGRAM_START_ADDRESS)) {
		fprintf(stderr, "error: .ROM file is larger than VM memory\n");
		fclose(rom);
		return false;
	}

	if (rom_size < 0) {
		fprintf(stderr, "error: cannot define .ROM size\n");
		fclose(rom);
		return false;
	}

	if (rom_size == 0) {
		fprintf(stderr, "error: .ROM file is empty\n");
		fclose(rom);
		return false;
	}

	if (fseek(rom, 0, SEEK_SET) != 0) {
		fprintf(stderr,
			"error: cannot seek to the beginning of .ROM\n");
		fclose(rom);
		return false;
	}

	rom_bytes_read = fread(vm->memory + CHIP8_PROGRAM_START_ADDRESS,
			       sizeof(uint8_t), (size_t)rom_size, rom);

	if (rom_bytes_read != (size_t)rom_size) {
		fprintf(stderr,
			"error: failed to read ROM (expected %ld bytes, got "
			"%zu)\n",
			rom_size, rom_bytes_read);
		fclose(rom);
		return false;
	}
	fclose(rom);
	return true;
}

void chip8_update_timers(struct chip8_vm *vm)
{
	if (!vm) {
		return;
	}
	if (vm->delay_timer > 0) {
		vm->delay_timer--;
	}

	if (vm->sound_timer > 0) {
		vm->sound_timer--;
	}
}

static enum chip8_status chip8_fetch(struct chip8_vm *vm, uint16_t *opcode)
{
	assert(vm != NULL && opcode != NULL);
	if (vm->register_PC >= CHIP8_MEMORY_SIZE - 1) {
		vm->last_pc = vm->register_PC;
		vm->last_opcode = 0;
		return CHIP8_PC_OUT_OF_BOUNDS;
	}

	uint8_t first_byte = vm->memory[vm->register_PC];
	uint8_t second_byte = vm->memory[vm->register_PC + 1];
	*opcode = ((uint16_t)first_byte << 8) | (uint16_t)second_byte;

	vm->last_opcode = *opcode;
	vm->last_pc = vm->register_PC;

	vm->register_PC += 2;
	return CHIP8_OK;
}

static enum chip8_status chip8_decode(struct chip8_vm *vm, uint16_t opcode)
{
	assert(vm != NULL);
	switch ((opcode & 0xF000) >> 12) {
	default:
		return CHIP8_UNKNOWN_OPCODE;
	}
}

enum chip8_status chip8_step(struct chip8_vm *vm)
{
	assert(vm != NULL);
	uint16_t opcode = 0;
	enum chip8_status fetch = chip8_fetch(vm, &opcode);
	if (fetch != CHIP8_OK) {
		return fetch;
	}
	enum chip8_status decode = chip8_decode(vm, opcode);
	if (decode != CHIP8_OK) {
		return decode;
	}
	return CHIP8_OK;
}

const char *chip8_status_str(enum chip8_status status)
{
	switch (status) {
	case CHIP8_OK:
		return "chip8 OK";
	case CHIP8_STACK_OVERFLOW:
		return "chip8 stack overflow";
	case CHIP8_STACK_UNDERFLOW:
		return "chip8 stack underflow";
	case CHIP8_PC_OUT_OF_BOUNDS:
		return "chip8 pc out of bounds";
	case CHIP8_UNKNOWN_OPCODE:
		return "chip8 unknown opcode";
	}
	return "chip8 unknown status";
}