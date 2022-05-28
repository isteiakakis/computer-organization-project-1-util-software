/*
 * Convert every assembly command to binary
 *
 * Format:
 * command_name(rd, rs, rt/immed)
 */

#include <string.h>
#include "commands.h"


// convert a command to a string of '0's and '1's
void binary_command_to_bit_string_bigEndian(binary_command_t command, char *bit_string){

	for(int i = 0; i < 32; i++){
		bit_string[31-i] = (command & 0x1) == 0 ? '0' : '1';
		command = command >> 1;
	}

	bit_string[32] = '\0';
}



// create functions for every R type command to convert it to binary

// opcode is the same, only the func field changes for each command
#define R_FUNCTION(command_name, func) R_FUNCTION_DECL(command_name) \
	{ return (0b100000<<26) | (rs<<21) | (rd<<16) | (rt<<11) | func ; }


R_FUNCTION(add,  0b110000)
R_FUNCTION(sub,  0b110001)
R_FUNCTION(and,  0b110010)
R_FUNCTION(or,   0b110011)
R_FUNCTION(not,  0b110100)
R_FUNCTION(nand, 0b110101)
R_FUNCTION(nor,  0b110110)
R_FUNCTION(sra,  0b111000)
R_FUNCTION(srl,  0b111001)
R_FUNCTION(sll,  0b111010)
R_FUNCTION(rol,  0b111100)
R_FUNCTION(ror,  0b111101)



// create functions for every I type command to convert it to binary

#define I_FUNCTION(command_name, opcode) I_FUNCTION_DECL(command_name) \
	{ return (opcode<<26) | (rs<<21) | (rd<<16) | immediate ; }


I_FUNCTION(li,    0b111000)
I_FUNCTION(lui,   0b111001)
I_FUNCTION(addi,  0b110000)
I_FUNCTION(nandi, 0b110010)
I_FUNCTION(ori,   0b110011)
I_FUNCTION(b,     0b111111)
I_FUNCTION(beq,   0b000000)
I_FUNCTION(bne,   0b000001)
I_FUNCTION(lb,    0b000011)
I_FUNCTION(sb,    0b000111)
I_FUNCTION(lw,    0b001111)
I_FUNCTION(sw,    0b011111)
