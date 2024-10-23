#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_words(const void* p1, const void* p2) {
	char* word1 = *(char* const*) p1;
	char* word2 = *(char* const*) p2;
	return strcmp(word1, word2);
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
	int input_size;
       	if (scanf("%d\n", &input_size) != 1) {printf("Invalid input size.\n"); return 1;}
	
	int word_count = 0;
	int letter_count = 0;
	// using getchar() to read word by word
	char temp;
	int word_length_malloc = init_word_length;
        int word_count_malloc = init_word_count;
	for (int i = 0; i < input_size; i++) {
                temp = getchar();  // current character
		// increase word length when exceeds
		if (letter_count == word_length_malloc) {
                        word_length_malloc = word_length_malloc + init_word_length;
                        words_arr[word_count] = realloc((char*)words_arr[word_count], word_length_malloc * sizeof(char));
                }

		
		// new word
                if (temp == ' ') {
			words_arr[word_count++][letter_count] = '\0';
			if (word_count == word_count_malloc) {
				int temp_malloc = word_count_malloc;
				word_count_malloc = word_count_malloc + init_word_count;
				words_arr = realloc((char**)words_arr, word_count_malloc * sizeof(char*));
				for (int i = temp_malloc; i < word_count_malloc; i++) {
					words_arr[i] = (char*)malloc(init_word_length * sizeof(char));
				}
			}
			letter_count = 0;
			word_length_malloc = init_word_length;
		}
                else words_arr[word_count][letter_count++] = temp;
        }
	// terminate when the input ends
	words_arr[word_count++][letter_count] = '\0';
	
	// sorting words
	qsort(words_arr, word_count, sizeof(char*), compare_words);	
	
	// print out sorted words with number of duplicates
	if (word_count == 1) printf("1 %s\n", words_arr[0]);
	else {
		int duplicates;
		for (int i = 0; i < word_count-1; i++) {
			duplicates = 1;
			while (i < word_count-1 && strcmp(words_arr[i], words_arr[i+1]) == 0) {duplicates++; i++;}
			if (i == word_count-2) {
				if (strcmp(words_arr[i], words_arr[i+1]) == 0) duplicates++;
				else {
					printf("%d ", duplicates);
					printf("%s\n", words_arr[i++]);
					duplicates = 1;
				}
			}
			printf("%d ", duplicates);
			printf("%s\n", words_arr[i]);
		}
	}

	// free memory
	for (int i = 0; i < word_count_malloc; i++) {
		free(words_arr[i]);
	}
	free(words_arr);
	
}
