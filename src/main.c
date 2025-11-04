#include <stdio.h>
#include <stdint.h>

#include "Chip8.h"
#include "tigr.h"

const char title[] = "Chip-8 Emulator :)";

int main()
{
	Chip8 chip = {0};


	printf("Info: Initializing Chip8 Emulator\n");
	chip8_init(&chip);

	printf("Info: Loading rom into Chip8\n");
	chip8_load_rom(&chip, "./roms/2-ibm-logo.ch8");

	printf("Info: Making Tigr Window\n");
	Tigr* window = tigrWindow(64, 32, title, 0);

	int num_cycles = 20;

	while(!tigrClosed(window) && !tigrKeyDown(window, TK_ESCAPE)){
		
		if(num_cycles > 0){

			uint16_t instruct = chip8_fetch(&chip);

			chip8_execute(&chip, instruct);

			chip8_display_fbuffer(&chip, window);
			num_cycles--;
		}

		

		tigrUpdate(window);
	}


	tigrFree(window);

	return 0;
}