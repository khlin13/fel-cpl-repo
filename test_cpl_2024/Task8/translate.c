#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "translate.h"

int readDict (char input_path[], Translator **pdict) {
	// dynamic array for dictionary
	int DEFAULT_SIZE = 2000;
	int dict_size = DEFAULT_SIZE; 

	FILE *f = fopen(input_path, "r");
	int count = 0;
	while (fscanf(f, "%s %s ", (*pdict)[count].eng, (*pdict)[count].tag) == 2) {
		printf("ENG: %s, TAG: %s\n", (*pdict)[count].eng, (*pdict)[count].tag);
		count++;
		
		if (count == dict_size) {
			dict_size += DEFAULT_SIZE;
		       	*pdict = realloc(*pdict, dict_size * sizeof(Translator));
		}
	}
	
	return count;
}


int translateFile (char source_path[], Translator **pdict, int dict_count, int language_source, int translation_found) {
	FILE *f = fopen(source_path, "r");
	int BUFFER_SIZE = 100;
	char buffer[BUFFER_SIZE];
	int newline = 0;

	while (fscanf(f, "%s ", buffer) == 1) {
		// checking newline after the current word
		int n_len = strcspn(buffer, "\n");
		printf("n_len: %d\n", n_len);
//		if (n_len != strcspn(buffer,0)) {
//			printf("---new line----");
//			newline = 1;
//			buffer[n_len] = 0;
//		}

		// choose which is the source language
		switch (language_source) {
			case 1:  // source - ENG
				for (int i = 0; i < dict_count; i++) {
					if(strcmp(buffer, (*pdict)[i].eng) == 0)  {
						printf("%s ", (*pdict)[i].tag);
						translation_found = 1;
						break;
					}
				}	
				break;
			case 2:  // source - TAG
				for (int i = 0; i < dict_count; i++) {
					if(strcmp(buffer, (*pdict)[i].tag) == 0)  {
						printf("%s ", (*pdict)[i].eng);
						translation_found = 1;
						break;
					}
				}	
				break;
			default:
				printf("Error: Wrong input for third argument\n");
				return -1;
		}

		if (newline) {
			printf("\n");
			newline = 0;
		}
	}

	fclose(f);

	return translation_found;
}

