#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "translate.h"

int readDict (char input_path[], Translator dict_array[]) {
	FILE *f = fopen(input_path, "r");
	int count = 0;
	while (fscanf(f, "%s %s ", dict_array[count].eng, dict_array[count].tag) == 2) {
//		printf("ENG: %s, TAG: %s\n", dict_array[count].eng, dict_array[count].tag);
		count++;
	}
	
	return count;
}


int translateFile (char source_path[], Translator dict_array[], int dict_count, int language_source, int translation_found) {
	FILE *f = fopen(source_path, "r");
	int BUFFER_SIZE = 10000;
	char buffer[BUFFER_SIZE];
	
	while (fgets(buffer, BUFFER_SIZE, f) != NULL) {
		buffer[strcspn(buffer, "\n")] = 0;  // remove newline character
		// parsing the line into words
		char *token;
		token = strtok(buffer, " ");
		while (token != NULL) {
			// choose which is the source language
			switch (language_source) {
				case 1:  // source - ENG
					for (int i = 0; i < dict_count; i++) {
						if(strcmp(token, dict_array[i].eng) == 0)  {
							printf("%s ", dict_array[i].tag);
							translation_found = 1;
							break;
						}
					}	
					break;
				case 2:  // source - TAG
					for (int i = 0; i < dict_count; i++) {
						if(strcmp(token, dict_array[i].tag) == 0)  {
							printf("%s ", dict_array[i].eng);
							translation_found = 1;
							break;
						}
					}	
					break;
				default:
					printf("Error: Wrong input for third argument\n");
					return -1;
			}
			token = strtok(NULL, " ");
		}
	}
	fclose(f);

	return translation_found;
}

