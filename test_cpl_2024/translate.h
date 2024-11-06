/* ------------------------------------------------
 * FILE NAME: translate.h
 * TAG NAME: TRANSLATE_H
 * ------------------------------------------------ */

#ifndef TRANSLATE_H
#define TRANSLATE_H

typedef struct {
	char eng[100];
	char tag[100];
} Translator;

// Reads dictionary file and construct an array of Translator structure
int readDict (char input_path[], Translator dict_array[]);

// Translates source file from either English or Tagalog to another
int translateFile (char source_path[], Translator dict_array[], int dict_count, int language_source, int translation_found);

#endif
