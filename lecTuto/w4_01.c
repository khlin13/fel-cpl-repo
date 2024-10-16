#include <stdio.h>
#include <stdlib.h>

int main() {
	char *input;
	int size = 8;
	int received_size = 0;
	input = malloc(size);
	char temp;
	do {
		temp = getchar();
		if (received_size == size) {
			size = size*2;
			input = realloc(input, size);
		}
		if (temp == 10) input[received_size] = '\0';  
		else input[received_size++] = temp;
	} while (temp != 10);

	printf("%s\n", input);
	free(input);

	return 0;
}
