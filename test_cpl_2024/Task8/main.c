#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "translate.h"

int main(int argc, char *argv[]) {
	if (argc != 4) {
		printf("Error: There should be 3 command line arguments\n");
		return -1;
	}
	
	
	/* -----------------------------------------
	 * argv[1] = dict file name
	 * argv[2] = name of file to translate
	 * argv[3] = source language (1=eng or 2=tag)
	 * ----------------------------------------- */
	
	// reading dictionary
	Translator *Eng2Tag = malloc(2000 * sizeof(Translator));	
	int dict_count = readDict(argv[1], &Eng2Tag);
	
	// language source
	int translation_found = 0;
	int auto_translation = 0;
	int language_source = atoi(argv[3]);

	if (language_source == 0) {
		auto_translation = 1;
		language_source = 1;
	}
	
	translation_found = translateFile (argv[2], &Eng2Tag, dict_count, language_source, translation_found);
	
	if(!translation_found) {
		if (auto_translation) {
			language_source = 2;
			auto_translation = 0;
			translation_found = translateFile (argv[2], &Eng2Tag, dict_count, language_source, translation_found);
		}
		else {
			printf("Error: Translation cannot be made by the given dictionary\n");
			return -1;
		}
	}

	printf("\n");	
	return 0;
}
