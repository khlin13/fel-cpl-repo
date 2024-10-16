#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	// pre-saved name
	char *my_name = "Kyaw Htet Lin";
	int my_name_size = 13;
	
	// reading input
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

        // compare input with my name
	if (received_size != my_name_size) {printf("different!!\n"); return 0;}
	int is_same = 1;
	for (int i = 0; i < received_size; i++) {
		//printf("itr %d: %c %c\n", i, input[i], my_name[i]);
		//if (input[i] != my_name[i]) {is_same = 0; break;}
	
		char alt_case;
		if ('A' <= input[i] && input[i] <= 'Z') {
			alt_case = input[i] + 'a' - 'A';
		}
		else if ('a' <= input[i] && input[i] <= 'z') {
			alt_case = input[i] - 'a' + 'A';
		}
		else alt_case = input[i];

		if (input[i] != my_name[i] && alt_case != my_name[i]) {is_same = 0; break;}
	}
	if (is_same) printf("%s\n", my_name);
	else printf("different!!\n");

        free(input);
				
	return 0;
}
