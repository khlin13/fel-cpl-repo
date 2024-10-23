#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_words(const void* p1, const void* p2) {
	char* word1 = *(char* const*) p1;
	char* word2 = *(char* const*) p2;
	return strcmp(word1, word2);
}


int read_input_sentence(char*** words_arr, int init_word_count, int init_word_length, int* word_count_malloc, int* word_count) {
	// reading input size
	int input_size;
       	if (scanf("%d\n", &input_size) != 1) {printf("Invalid input size.\n"); return 1;}
	// reading characters by getchar()
	int word_length_malloc = init_word_length;  // size of char** allocation
	int letter_count = 0;  // number of chars in each word (reused in each iteration)
	char temp;
	for (int i = 0; i < input_size; i++) {
                temp = getchar();  // current character	
		if (letter_count == word_length_malloc) {  // increase word length when exceeds
                        word_length_malloc = word_length_malloc + init_word_length;
                        (*words_arr)[*word_count] = realloc((char*)(*words_arr)[*word_count], word_length_malloc * sizeof(char));
                }
		
                if (temp == ' ') {  // move to another char* pointer if space is found
			(*words_arr)[(*word_count)++][letter_count] = '\0';
			if (*word_count == *word_count_malloc) {  // increase char** size by the initial size
				int temp_malloc = *word_count_malloc;
				*word_count_malloc = *word_count_malloc + init_word_count;
				*words_arr = realloc((char**)(*words_arr), *word_count_malloc * sizeof(char*));
				for (int i = temp_malloc; i < *word_count_malloc; i++) {  
					// create char* array for newly allocated pointers
					(*words_arr)[i] = (char*)malloc(init_word_length * sizeof(char));
				}
			}
			// reset letter size and count for new word
			letter_count = 0;
			word_length_malloc = init_word_length;
		}
                else (*words_arr)[*word_count][letter_count++] = temp;  // store char
        }
	// terminate when the input ends
	(*words_arr)[(*word_count)++][letter_count] = '\0';

	return 0;
}


void print_words(char*** words_arr, int word_count) {
	// print out sorted words with number of duplicates
	if (word_count == 1) printf("1 %s\n", (*words_arr)[0]);
	else {
		int duplicates;
		for (int i = 0; i < word_count-1; i++) {
			duplicates = 1;
			while (i < word_count-1 && strcmp((*words_arr)[i], (*words_arr)[i+1]) == 0) {duplicates++; i++;}
			if (i == word_count-2) {
				if (strcmp((*words_arr)[i], (*words_arr)[i+1]) == 0) duplicates++;
				else {
					printf("%d ", duplicates);
					printf("%s\n", (*words_arr)[i++]);
					duplicates = 1;
				}
			}
			printf("%d ", duplicates);
			printf("%s\n", (*words_arr)[i]);
		}
	}
}


int main() {
	// constructing an array of words
	int init_word_count = 16;
	int init_word_length = 8;
	char** words_arr = (char**)malloc(init_word_count * sizeof(char*));
	for (int i = 0; i < init_word_count; i++) {
		words_arr[i] = (char*)malloc(init_word_length * sizeof(char));
	}

	// reading input
        int word_count_malloc = init_word_count;  // size of char* allocation
	int word_count = 0;  // number of words stored in the array
	int error = read_input_sentence(&words_arr, init_word_count, init_word_length, &word_count_malloc, &word_count);
	if (error != 0) return error; 
	
	// sorting words
	qsort(words_arr, word_count, sizeof(char*), compare_words);	
	
	// print the result to the display
	print_words(&words_arr, word_count);

	// free memory
	for (int i = 0; i < word_count_malloc; i++) {
		free(words_arr[i]);
	}
	free(words_arr);
	
}
