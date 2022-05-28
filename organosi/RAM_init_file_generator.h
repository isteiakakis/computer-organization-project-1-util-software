/*
 * Generate files for RAM initialization
 */

#ifndef RAM_INIT_FILE_GENERATOR_H
#define RAM_INIT_FILE_GENERATOR_H

void generate_rom_file_sequential_numbers(const char *pathname);
void generate_rom_file_with_commands(const char *pathname, const binary_command_t commands[], int length);

#endif
