/*
 * Convert every assembly command to binary
 *
 * Format:
 * command_name(rd, rs, rt/immed)
 */

#ifndef COMMANDS_H
#define COMMANDS_H


typedef unsigned binary_command_t; // represents the binary command
typedef unsigned short binary_command_field_t; // represents each field of the binary command (i.e. opcode, rs, rd, rt, func, immediate)


// convert a command to a string of '0's and '1's
void binary_command_to_bit_string_bigEndian(binary_command_t c, char *bit_string);


// create functions for every R type command to convert it to binary
#define	R_FUNCTION_DECL(commandName) binary_command_t commandName(binary_command_field_t rd, binary_command_field_t rs, binary_command_field_t rt)

R_FUNCTION_DECL(add);
R_FUNCTION_DECL(sub);
R_FUNCTION_DECL(and);
R_FUNCTION_DECL(or);
R_FUNCTION_DECL(not);
R_FUNCTION_DECL(nand);
R_FUNCTION_DECL(nor);
R_FUNCTION_DECL(sra);
R_FUNCTION_DECL(srl);
R_FUNCTION_DECL(sll);
R_FUNCTION_DECL(rol);
R_FUNCTION_DECL(ror);



// create functions for every I type command to convert it to binary
#define	I_FUNCTION_DECL(commandName) binary_command_t commandName(binary_command_field_t rd, binary_command_field_t rs, binary_command_field_t immediate)

I_FUNCTION_DECL(li);
I_FUNCTION_DECL(lui);
I_FUNCTION_DECL(addi);
I_FUNCTION_DECL(nandi);
I_FUNCTION_DECL(ori);
I_FUNCTION_DECL(b);
I_FUNCTION_DECL(beq);
I_FUNCTION_DECL(bne);
I_FUNCTION_DECL(lb);
I_FUNCTION_DECL(sb);
I_FUNCTION_DECL(lw);
I_FUNCTION_DECL(sw);


#endif
