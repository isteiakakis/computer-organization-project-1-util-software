/*
 * Generate a 32 bit random integer
 */

#include <stdlib.h>
#include <time.h>

int rand32(){

	// in my system: RAND_MAX == 0x7fffffff
	// (maximum signed positive 4 byte integer)

	static int callCounter = 0; // used to call srand() only once

	if(callCounter == 0){
		srand(time(0));
		callCounter++;
	}

	int number = rand(); // random (but positive) number

	// change the sign randomly
	if(rand()%2){
		number = -number;
	}

	return number;
}
