#include <stdio.h>
#include <stdlib.h>
#include "calculator.h"


/* --------------------------------------- *
| 				 	    |
|		MAIN FUNCTION		    |
|					    |
 * --------------------------------------- */

int main(int argc, char *argv[]) {

	/* ---------------------------------
	************** INPUTS **************
	count1  : int <100
	operand1: less than 100 digits
	operator: string <+, -, *, />
	count2  : int <100
	operand2: less than 100 digits
	--------------------------------- */

	int count1, count2, neg1, neg2;
	char *operand1, *operand2, *result;
	char operator[10], buffer[20];
	

	/********* READING INPUTS **********/

	if (fgets(buffer, 10, stdin) == NULL)                   // count1
		{printf("Error: wrong input format\n"); return 1;}         
	count1 = atoi(buffer);


	// dynamic allocation for strings	
	operand1 = (char*) malloc((count1+3) * sizeof(char)); 	// count + (minus) + \n + \0
	if (fgets(operand1, count1+3, stdin) == NULL) 			// operand1
		{printf("Error: wrong input format\n"); return 1;}         
	if (isnumber(&operand1, count1, &neg1) != 0) return 3;


	if (fgets(operator, 10, stdin) == NULL)	  			// operator
		{printf("Error: wrong input format\n"); return 1;}         
	int operation = operationType(operator);
	if (operation == 0) return 2;


	if (fgets(buffer, 10, stdin) == NULL)	  		// count2
		{printf("Error: wrong input format\n"); return 1;}         
	count2 = atoi(buffer);
	

	operand2 = (char*) malloc((count2+3) * sizeof(char)); 	// allocate operand2
	if (fgets(operand2, count2+3, stdin) == NULL) 		// operand2
		{printf("Error: wrong input format\n"); return 1;}         
	if (isnumber(&operand2, count2, &neg2) != 0) return 3;


	/*********** CALCULATION ***********/

	int error = calculate(&result, operation, &operand1, count1, neg1, &operand2, count2, neg2);
	if (error) return error; // error is returned when the operator is invalid
	

	/********** DE-ALLOCATION **********/
	free(operand1);
	free(operand2);
	free(result);
	return 0;
}
