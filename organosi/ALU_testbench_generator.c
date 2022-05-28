/*
 * Generate testbench for ALU with random operants
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "rand32.h"
#include "ALU_testbench_generator.h"



#define GENERATE(operation) operation ## _testbench(file, numbers, HOW_MANY)

void ALU_generate_all(const char *pathname){

	// generate 20 pair of numbers (ALU operants)
	int HOW_MANY = 20;

	int numbers[HOW_MANY][2];
	for (int i = 0; i < HOW_MANY; ++i){
		numbers[i][0] = rand32();
		numbers[i][1] = rand32();
	}

	int file = open(pathname, O_RDWR | O_CREAT | O_TRUNC, 0666);

	GENERATE(add);
	GENERATE(sub);
	GENERATE(and);
	GENERATE(or);
	GENERATE(not);
	GENERATE(nand);
	GENERATE(nor);
	GENERATE(sra);
	GENERATE(srl);
	GENERATE(sll);
	GENERATE(rol);
	GENERATE(ror);

	close(file);
}





#define ALU_OP(name, Op) "-- " #name "\n"						\
				  			"Op <= \"" #Op "\";\n\n"

#define ALU_OPERANTS  "-- time: %lu ns\n" 								\
					  "A <= x\"%08x\"; -- %d\n" 						\
					  "B <= x\"%08x\"; -- %d\n" 						\
					  "-- result... \t hex: %08x \t decimal: %d\n" 		\
					  "-- Cout: %d \t Ovf: %d\n" 						\
					  "\nwait for 100 ns;\n\n",  						\
					  nanosec, 											\
					  A, A, 											\
					  B, B, 											\
					  result, result, 									\
					  cout, ovf 	


static unsigned long nanosec = 0;
static int A, B, result, cout, ovf;


void add_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(ADD, 0000));

	long extendedResult;
	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = A + B;
		extendedResult = ( ((long)A) & 0xffffffff ) + ( ((long)B) & 0xffffffff );
		cout = (int)(extendedResult >> 32) & 0x1; // get only the 33rd bit

		if ( ((A>0 && B>0) || (A<0 && B<0)) && ((A>0 && result<0) || (A<0 && result>0)) ){ // A, B have the same sign and the result has different sign
			ovf = 1;
		}else{
			ovf = 0;
		}

		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void sub_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(SUB, 0001));

	long extendedResult;
	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = A - B;
		extendedResult = ( ((long)A) & 0xffffffff ) - ( ((long)B) & 0xffffffff );
		cout = (int)(extendedResult >> 32) & 0x1; // get only the 33rd bit

		if ( ((A>0 && -B>0) || (A<0 && -B<0)) && ((A>0 && result<0) || (A<0 && result>0)) ){ // A, -B have the same sign and the result has different sign
			ovf = 1;
		}else{
			ovf = 0;
		}

		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void and_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(AND, 0010));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = A & B;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void or_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(OR, 0011));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = A | B;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void not_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(NOT, 0100));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		result = ~A;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void nand_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(NAND, 0101));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = ~(A & B);
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void nor_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(NOR, 0110));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		B = numbers[i][1];
		result = ~(A | B);
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void sra_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(SRA, 1000));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		result = A >> 1;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void srl_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(SRL, 1001));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		result = ((unsigned)A) >> 1;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void sll_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(SLL, 1010));

	cout = ovf = 0;

	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		result = A << 1;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void rol_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(ROL, 1100));

	cout = ovf = 0;

	int MSB;
	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		MSB = ((unsigned)A) >> 31;
		result = (A<<1) | MSB;
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}

void ror_testbench(int file, int numbers[][2], int length){

	dprintf(file, ALU_OP(ROR, 1101));

	cout = ovf = 0;

	int LSB;
	for (int i = 0; i < length; ++i){
		A = numbers[i][0];
		LSB = A % 2;
		result = (((unsigned)A)>>1) | (LSB<<31);
		dprintf(file, ALU_OPERANTS);

		nanosec += 100;
	}

	dprintf(file, "\n\n\n\n");
}