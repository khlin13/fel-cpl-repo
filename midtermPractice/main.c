#include <stdio.h>
#include "numeric.h"

int main(int argc, char *argv[]) {
	// creating dictionaries for numbers and orders
	char* num_file = "test_cpl_2023/numbers_en.txt";
	char* orders_file = "test_cpl_2023/orders_en.txt";
	NumberDict numbers_word[35];
	NumberDict orders_word[5];
	int num_count = read_dict(num_file, numbers_word);
	if (num_count == -1) return 1;
	int orders_count = read_dict(orders_file, orders_word);
	if (orders_count == -1) return 1;
	
	int INPUT_SIZE = 200;
	char input[INPUT_SIZE];
	while (fgets(input, INPUT_SIZE, stdin) != NULL) {
		perform_calculation(input, numbers_word, num_count, orders_word, orders_count);
	}
	
	return 0;
}
