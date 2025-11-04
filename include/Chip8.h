#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "tigr.h"

#define START_ADDRESS 0x200

typedef struct {
	uint8_t 	v[16];
	uint16_t	index;
	uint8_t		stack[64];
	uint8_t		sptr;
	uint8_t		dtimer;
	uint8_t		stimer;
	uint64_t	fbuffer[32];
	uint16_t	pc;
	uint8_t		memory[4096];
} Chip8;

void chip8_init(Chip8* c);

void chip8_load_rom(Chip8* c, char* filename);

void chip8_dump_mem(Chip8* c);

void chip8_dump_fbuffer(Chip8* c);

void chip8_display_fbuffer(Chip8* c, Tigr* bmp);

uint16_t chip8_fetch(Chip8* c);

void chip8_execute(Chip8* c, uint16_t instruct);