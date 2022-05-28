/*
 * Generate files for RAM initialization
 */

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "commands.h"

int RAM_size = 0x800; // in words (word size is 4 bytes)

void generate_rom_file_sequential_numbers(const char *pathname){

	int file = open(pathname, O_RDWR | O_CREAT | O_TRUNC, 0666);

	char bit_string[33];

	for (int i = 0; i < RAM_size; ++i){
		binary_command_to_bit_string_bigEndian(i, bit_string);
		bit_string[32] = '\n';
		write(file, bit_string, 33);
	}

	close(file);
}

void generate_rom_file_with_commands(const char *pathname, const binary_command_t commands[], int length){

	int file = open(pathname, O_RDWR | O_CREAT | O_TRUNC, 0666);

	char bit_string[33];

	// write the commands to RAM (text segment)
	for (int i = 0; i < length; ++i){
		binary_command_to_bit_string_bigEndian(commands[i], bit_string);
		bit_string[32] = '\n';
		write(file, bit_string, 33);
	}

	// fill the rest RAM with zeros
	for (int i = length; i < RAM_size; ++i){
		binary_command_to_bit_string_bigEndian(0, bit_string);
		bit_string[32] = '\n';
		write(file, bit_string, 33);
	}

	close(file);
}
