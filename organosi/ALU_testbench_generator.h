/*
 * Generate testbench for ALU with random operants
 */

#ifndef ALU_TESTBENCH_GENERATOR_H
#define ALU_TESTBENCH_GENERATOR_H

void ALU_generate_all(const char * pathname);
void add_testbench(int file, int numbers[][2], int length);
void sub_testbench(int file, int numbers[][2], int length);
void and_testbench(int file, int numbers[][2], int length);
void or_testbench(int file, int numbers[][2], int length);
void not_testbench(int file, int numbers[][2], int length);
void nand_testbench(int file, int numbers[][2], int length);
void nor_testbench(int file, int numbers[][2], int length);
void sra_testbench(int file, int numbers[][2], int length);
void srl_testbench(int file, int numbers[][2], int length);
void sll_testbench(int file, int numbers[][2], int length);
void rol_testbench(int file, int numbers[][2], int length);
void ror_testbench(int file, int numbers[][2], int length);

#endif
