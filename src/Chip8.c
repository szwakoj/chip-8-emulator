#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "Chip8.h"
#include "tigr.h"

void chip8_init(Chip8* c)
{
	c->pc = START_ADDRESS;
}

void chip8_load_rom(Chip8* c, char* filename)
{
	FILE* rom_ptr = fopen(filename, "rb");

	if(rom_ptr == NULL){
		fprintf(stderr, "Error: Could not open ROM file\n");
		return;
	}


	size_t bytes_read = fread(&c->memory[START_ADDRESS], 1, 4096 - START_ADDRESS, rom_ptr);

	fclose(rom_ptr);

	fprintf(stdout, "Info: Loaded %ld bytes of memory into Chip-8 memory\n", bytes_read);

	return;
}

void chip8_dump_mem(Chip8* c)
{
	int addr = START_ADDRESS;

	while (addr <= 0xFFF) {
		printf("%02x", c->memory[addr++]);

		if(addr % 2 == 0)
			printf(" ");

		if(addr % 16 == 0)
			printf("\n");
	}
}

void chip8_dump_fbuffer(Chip8* c)
{
	for(int i = 0; i < 32; i++) {
		printf("%064lb\n", c->fbuffer[i]);
	}
}

void chip8_display_fbuffer(Chip8* c, Tigr* bmp) 
{
	for(int i = 0; i < 32; i++) {

		uint64_t line = c->fbuffer[i];

		for(int j = 0; j < 64; j++){
			int bit = (line >> (63 - j)) & 1;
			if(bit)
				bmp->pix[i * 64 + j] = tigrRGB(0xFF, 0xFF, 0xFF);
			else
				bmp->pix[i * 64 + j] = tigrRGB(0x00, 0x00, 0x00);
		}
		
	}
}

uint16_t chip8_fetch(Chip8* c)
{
	uint16_t instruct = (uint16_t)c->memory[c->pc++] << 8;
	instruct |= (uint16_t)c->memory[c->pc++];

	return instruct;
}

void chip8_execute(Chip8* c, uint16_t instruct)
{
	
	// Decoding instruction into parts
	uint16_t opt_code = (instruct & 0xF000);
	uint16_t x = 		(instruct & 0x0F00) >> 8;
	uint16_t y = 		(instruct & 0x00F0) >> 4;
	uint16_t n = 		(instruct & 0x000F);


	switch (opt_code) {
	case 0x0000:
		// 00E0 - Clear fbuffer
		memset(c->fbuffer, 0x00, sizeof(c->fbuffer));
		break;
	case 0x6000:
		// 6xnn - Sets v[x] with value nn
		c->v[x] = instruct & 0x00FF;
		break;
	case 0x7000:
		// 7xnn - Adds nn to v[x]
		c->v[x] += instruct & 0x00FF;
		break;
	case 0xA000:
		// Annn - Sets index to nnn
		c->index = instruct & 0x0FFF;
		break;
	case 0xD000:
		// Dxyn - Display n-byte sprite starting at memory[index] at fbuffer(v[x], v[y])
		// sets v[f] to collition
		uint8_t vx = c->v[x];
		uint8_t vy = c->v[y];
		c->v[0xF] = 0;

		for (int i = 0; i < n; i++){
			uint8_t sprite_line = c->memory[c->index + i];

			uint8_t row = (vy + i) % 32;

			uint64_t shifted = ((uint64_t)sprite_line) << ((64 - (8-1)) - (vx % 64));

			if(c->fbuffer[row] & shifted){
				c->v[0xF] = 1;
			}

			c->fbuffer[row] = c->fbuffer[row] ^ shifted;
		}

		break;

	default:
		fprintf(stderr, "Error: Unknown instruction\n");
		break;
	}

}