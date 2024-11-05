#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "calculator.h"

int isnumber(char** pString, int count, int* neg) {
	int i = 0;
	*neg = 0;
	if ((*pString)[0] == '-') {*neg = 1; i++;}
	for (; i < count; i++) {
		if (!isdigit((*pString)[i])) {
			printf("Error: wrong operands\n"); 
			return 3;
		}
	}
	return 0;
}

int operationType(char* operator) {
	int operation = 0;
	if(strcmp(operator,"+\n") == 0) {
		operation = 1;
	} else if (strcmp(operator, "-\n") == 0) {
		operation = 2;
	} else if (strcmp(operator, "*\n") == 0) {
		operation = 3;
	} else if (strcmp(operator, "/\n") == 0) {
		operation = 4;
	} else {
		printf("Error: wrong operator\n");
	}
	return operation;
}

int add2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size) {
	int result_count = max_size;

	*result = malloc((max_size+3) * sizeof(char));
	int size_diff = max_size - min_size;
	int carry = 0;
	char* result_ = malloc((max_size+3) * sizeof(char));
	
	for (int i = max_size-1; i >= size_diff; i--) {
		int digit = ((*big_num)[i] - '0') + ((*small_num)[i-size_diff] - '0') + carry;
		result_[i] = (digit % 10) + '0';
		carry = digit/10;
	}
	for (int i = size_diff-1; i >= 0; i--) {
		int digit = ((*big_num)[i] - '0') + carry;
		result_[i] = (digit % 10) + '0';
		carry = digit/10;
	}
	// terminate the string
	result_[result_count] = 0;
	
	if (carry) {
		// prepend it at the beginning
		memcpy(*result+1, result_, ++result_count);
		(*result)[0] = carry + '0';
	}
	else strcpy(*result, result_);
	
	free(result_);
	return result_count;
}

int subtract2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size) {
	int result_count;  // return count
	
	*result = malloc((max_size+3) * sizeof(char));
	int size_diff = max_size - min_size;
	int carry = 0;
	int idx = 0;
	char *result_ = malloc((max_size+3) * sizeof(char));

	for (int i = max_size-1; i >= size_diff; i--) {
		int digit = ((*big_num)[i] - '0') - ((*small_num)[i-size_diff] - '0') - (carry);
		carry = 0;
		if (digit < 0) {digit = digit + 10; carry = 1;}
		if (digit > 0) idx = i;
		result_[i] = digit + '0';
	}
	for (int i = size_diff-1; i >= 0; i--) {
		if (carry) {
			int digit = (*big_num)[i] - '0' - (carry);
			carry = 0;
			if (digit < 0) {digit = digit + 10; carry = 1;}
			if (digit > 0) idx = i;
			result_[i] = digit + '0';
		}
		else {
			result_[i] = (*big_num)[i];
			idx = i;
		}
	}
	memcpy(*result, result_+idx, max_size+1-idx);
	result_count = max_size-idx;
	// terminate the string
	(*result)[result_count] = 0;

	free(result_);	
	return result_count;
}

int multiply2Numbers(char** result, char** big_num, int max_size, char** small_num, int min_size) {
	int result_count = max_size + min_size;  // return count
	
	*result = malloc((result_count + 1) * sizeof(char));
	char* result_ = (char*) calloc(result_count + 1, sizeof(char));
	int carry = 0;
	for (int j = min_size-1; j >= 0; j--) {
		while((*small_num)[j] == '0') j--;
		for (int i = max_size-1; i >= 0; i--) {
			int digit = ((*big_num)[i] - '0') * ((*small_num)[j] - '0') + carry;
			if(result_[i+j+1]) 
				digit += result_[i+j+1] - '0'; 	
			result_[i+j+1] = digit % 10 + '0';
			carry = digit / 10;	
		}
		result_[j] = carry + '0';
		carry = 0;
	}
	// terminate the string
	result_[result_count] = 0;

	if (result_[0] == '0') {
		memcpy(*result, result_+1, result_count);
		result_count--;
	}
	else strcpy(*result, result_);
	
	free(result_);
	return result_count;
}

int divide2Numbers(char** result, char** operand1, int count1, char** operand2, int count2, int swap_operand, int max_size) {
	int result_size;
	*result = malloc((max_size+1) * sizeof(char));
	if (swap_operand) {
		(*result)[0] = '0';
		(*result)[1] = 0;
		result_size = 1;
	}
	else if (strcmp(*operand2, "1") == 0) {
		strcpy(*result, *operand1);
		result_size = count1;
	}
	else {
		/* --------------------------------------------------------------------------------
		********************************** BINARY-INCREMENT *******************************
		*********************************** DIVISION STEPS ********************************
		1] declare char* temp to store the value which will be subtracted from the operand1
		2] assign the initial value of temp same as operand2
		3] remainder = operand2 - temp
		4] temp = temp * 2
		5] if (remainder < temp), repeat steps 2 to 5 again until (remainder < operand2)
		-------------------------------------------------------------------------------- */
		
		// initial declaration
		int qcount = count1;  // for quotient
		int dcount = count2;  // for divider
		char* rem = malloc((count1 + count2) * sizeof(char));
		char* temp = malloc((count1 + count2) * sizeof(char));
		char* quotient = malloc((count1 - count2 + 3) * sizeof(char));
		char* q = malloc((count1 - count2 + 3) * sizeof(char));
		char *two = "2";
		// set initial values for quotient
		int quotient_size, q_size;
		quotient[0] = '0'; quotient[1] = 0; quotient_size = 1;
		q[0] = '1'; q[1] = 0; q_size = 1;
		
		// step 2
		strcpy(rem, *operand1);  // length = qcount
		strcpy(temp, *operand2); // length = dcount
		while(1) {
			if (qcount > dcount || (qcount==dcount && strcmp(rem,temp)>=0)) { // if rem is still than temp
				// subtract temp from rem
				char* rem_;
				qcount = subtract2Numbers(&rem_, &rem, qcount, &temp, dcount);  // step 3
				strcpy(rem, rem_);
				free(rem_);
				
				// update quotient value
				if (quotient_size >= q_size) { // quotient = quotient + q;
					char* quotient_;
					quotient_size = add2Numbers(&quotient_, &quotient, quotient_size, &q, q_size);
					strcpy(quotient, quotient_);
					free(quotient_);
				}
				else {                         // quotient = q + quotient;
					char* quotient_;
					quotient_size = add2Numbers(&quotient_, &q, q_size, &quotient, quotient_size);
					strcpy(quotient, quotient_);
					free(quotient_);
				}
				
				// increase the divider by double
				char* temp_;
				dcount = add2Numbers(&temp_, &temp, dcount, &temp, dcount);     // step 4
				strcpy(temp, temp_);
				free(temp_);

				// q is also doubled
				char* q_;
				q_size = multiply2Numbers(&q_, &q, q_size, &two, 1);
				strcpy(q, q_);
				free(q_);
			}
			else if (q_size > 1 || strcmp(q, "1") > 0) {  // reset temp when temp exceeds rem
				q[0] = '1'; q[1] = 0; q_size = 1;
				strcpy(temp, *operand2); // length = dcount
				dcount = count2;
			}
			else break;
		}
		// assign result value with quotient
		strcpy(*result, quotient);
		result_size = quotient_size;

		// free dynamic allocation
		free(rem); free(temp); 
		free(quotient); free(q);
	}

	return result_size;
}

int calculate(char** result, int operation, char** operand1, int count1, int neg1, char** operand2, int count2, int neg2) {
	// handling minus sign + reformatting
	char *operand1_u = malloc((count1+1) * sizeof(char));
       	char *operand2_u = malloc((count2+1) * sizeof(char));
	if (neg1) memcpy(operand1_u, *operand1+1, count1);
	else memcpy(operand1_u, *operand1, count1);
	operand1_u[count1] = 0;
	if (neg2) memcpy(operand2_u, *operand2+1, count2);
	else memcpy(operand2_u, *operand2, count2);
	operand2_u[count2] = 0;
	
	// swapping operands by length for simpler calculation
	int swap_operand;
       	if (count1 == count2) swap_operand= (strcmp(operand1_u, operand2_u) >= 0) ? 0 : 1;
	else swap_operand = (count1 >= count2) ? 0 : 1;
	int max_size = swap_operand ? count2 : count1;
	int min_size = swap_operand ? count1 : count2;
	int result_neg = 0;
	char *big_num = swap_operand ? operand2_u : operand1_u;
	char *small_num = swap_operand ? operand1_u : operand2_u;
	
	// perform four basic calculation
	switch (operation) {
	case 1:  // add
		if (neg1 == neg2) {
			add2Numbers(result, &big_num, max_size, &small_num, min_size);
			result_neg = neg1;
		}
		else { 
			subtract2Numbers(result, &big_num, max_size, &small_num, min_size);
			result_neg = swap_operand ? neg2 : neg1;
		}
		break;
	case 2:  // subtract
		if (neg1 == neg2) {
			subtract2Numbers(result, &big_num, max_size, &small_num, min_size);
			result_neg = swap_operand ? !neg1 : neg1;
		}
		else {
			add2Numbers(result, &big_num, max_size, &small_num, min_size);
			result_neg = neg1;
		}
		break;
	case 3:  // multiply
		multiply2Numbers(result, &big_num, max_size, &small_num, min_size);
		result_neg = (neg1 == neg2) ? 0 : 1;
		break;
	case 4:  // divide
		divide2Numbers(result, &operand1_u, count1, &operand2_u, count2, swap_operand, max_size);
		result_neg = (neg1 == neg2) ? 0 : 1;
		break;
	default:
		printf("Error: wrong operator\n");
		return 2;
	}
	if (result_neg) printf("-");
	printf("%s", *result);

	// free dynamic allocation	
	free(operand1_u);
	free(operand2_u);
	return 0;
}
