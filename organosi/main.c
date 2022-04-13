#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "ALU_testbench_generator.h"
#include "commands.h"
#include "RAM_init_file_generator.h"



// save every file inside the generated_files directory
#define PATHNAME(filename) "generated_files/" filename


void program1(char *pathname);
void program2(char *pathname);
void program3(char *pathname); // every command with random arguments

int main(int argc, char const *argv[])
{
	/*
	 * in my system: int type is 4 bytes
	 * and RAND_MAX (used from rand()) is the maximum signed int value (0x7fffffff)
	 */


	// ALU_generate_all( PATHNAME("ALU_random_generated_testbench.vhd") );
	// generate_rom_file_sequential_numbers( PATHNAME("rom.data") );
	// program1( PATHNAME("program1.data") );
	// program2( PATHNAME("program2.data") );
	program3( PATHNAME("program3.data") );



	return 0;
}


/*
 * command_name(rd, rs, rt/immed)
 */

void program1(char *pathname){
	binary_command_t commands[] = {
		addi(5, 0, 8),		// addi r5,r0,8
		ori(3, 0, 0xABCD),	// ori r3,r0,ABCD
		sw(3, 0, 4),		// sw r3,4(r0)
		lw(10, 5, -4),		// lw r10,-4(r5)
		lb(16, 0, 4),		// lb r16,4(r0)
		nand(4, 10, 16)		// nand r4,r10,r16
	};

	generate_rom_file_with_commands(pathname, commands, 6);
}

void program2(char *pathname){
	binary_command_t commands[] = {
		bne(5, 5, 8),	// bne r5,r5,8
		b(0, 0, -2),	// b -2
		addi(1, 0, 1)	// addi r1,r0,1
	};

	generate_rom_file_with_commands(pathname, commands, 3);
}



extern int RAM_size;

/*
 * every command with random arguments
 */
void program3(char *pathname){

	binary_command_t commands[] = {
		li(0, 0, 621),
		li(1, 0, 1),
		li(2, 0, 2),
		li(3, 0, 3),
		li(4, 0, 4),
		li(5, 0, 5),
		li(6, 0, 6),
		li(7, 0, 7),
		li(8, 0, 8),
		li(9, 0, 9),
		li(10, 0, 10),
		li(11, 0, 11),
		li(12, 0, 12),
		li(13, 0, 13),
		li(14, 0, 14),
		li(15, 0, 15),
		li(16, 0, 16),
		li(17, 0, 17),
		li(18, 0, 18),
		li(19, 0, 19),
		li(20, 0, 20),
		li(21, 0, 21),
		li(22, 0, 22),
		li(23, 0, 23),
		li(24, 0, 24),
		li(25, 0, 25),
		li(26, 0, 26),
		li(27, 0, 27),
		li(28, 0, 28),
		li(29, 0, 29),
		li(30, 0, 30),
		li(31, 0, 31),
		add(2, 5, 19),
		sub(12, 1, 3),
		and(30, 11, 26),
		or(12, 31, 12),
		not(15, 29, 22),
		nand(4, 20, 30),
		nor(10, 5, 19),
		sra(14, 12, 23),
		srl(25, 25, 11),
		sll(6, 4, 12),
		rol(5, 13, 24),
		ror(7, 8, 9),
		li(10, 0, 16),
		lui(16, 0, -123),
		addi(4, 12, 1234),
		nandi(13, 12, -111),
		ori(27, 20, -487),
		li(2, 0, 3),
		li(10, 0, 16),
		b(0, 0, 1),
		beq(12, 12, 1),
		bne(0, 2, -2),
		lb(11, 10, -4),
		sb(12, 10, 4),
		lw(13, 10, 4),
		sw(14, 10, 0)

	};

	generate_rom_file_with_commands(pathname, commands, 58); // 58 commands


	/*
	 * initialize the data segment with sequential numbers
	 */
	int file = open(pathname, O_RDWR, 0666);
	int fileLineLength = 32 + 1; // 32 bits plus new line character, every line is a word
	int data_segment_start = 0x400 >> 2; // word address
	lseek(file, data_segment_start * fileLineLength, SEEK_SET);

	char bit_string[33];

	// fill the data segment of RAM with sequential numbers starting from 0
	for (int i = data_segment_start; i < RAM_size; ++i){
		binary_command_to_bit_string_bigEndian(i - data_segment_start, bit_string); // use this function to convert an integer to a 32 bit string
		bit_string[32] = '\n';
		write(file, bit_string, 33);
	}

	close(file);
}
