#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "numeric.h"

typedef struct numberDictTag NumberDict;

int read_dict(char *filepath, NumberDict numbers_word[]) {
	int count = 0;
	FILE *f = fopen(filepath, "r");
	if (f == NULL) return -1;
	while(fscanf(f, "%s %d ", numbers_word[count].in_word, &numbers_word[count].numeric) == 2) {
		count++;
	}

	fclose(f);
	return count;
}


int perform_calculation(char input[], NumberDict numbers_word[], int num_count, NumberDict orders_word[], int orders_count) {
	// remove newline from input
	input[strcspn(input,"\n")] = 0;

	int operation = 0;
	// split into two numbers and check the operation
	char *token;
	int num[] = {0, 0};
	int is_found = 0;
	int cur_num = 0;
	int temp = 0;
	token = strtok(input, " ");

	while (token != NULL) {
//		printf("word: %s\n", token);	
		if (strcmp(token, "plus") == 0) {
			operation = 1;
			num[cur_num++] += temp;
			temp = 0;
			is_found = 1;
		}
		else if (strcmp(token, "minus") == 0) {
			operation = 2;
			num[cur_num++] += temp;
			temp = 0;
			is_found = 1;
		}

		if (!is_found) {
			for (int i = 0; i < orders_count; i++) {
				if (strcmp(token, orders_word[i].in_word) == 0) {
					num[cur_num] += temp * orders_word[i].numeric;
					temp = 0;
					is_found = 1;
					break;
				}
			}
		}

		if (!is_found) {
			for (int i = 0; i < num_count; i++) {
				if (strcmp(token, numbers_word[i].in_word) == 0) {
					temp += numbers_word[i].numeric;
					is_found = 1;
					break;
				}
			}
		}
//		printf("num: %i temp:%i\n", num[cur_num], temp);	
		// continue to another word
		token = strtok(NULL, " ");
		is_found = 0;
	}
	num[cur_num] += temp;
//	printf("num1: %i num2:%i\n", num[0], num[1]);	

	int result;
	switch (operation) {
		case 1:  // plus
			result = num[0] + num[1];
			break;

		case 2:  // minus
			result = num[0] - num[1];
			break;
	}
	printf("%d\n", result);
}

