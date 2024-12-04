#include <stdlib.h>
#include <stdio.h>
#include "my_string.h"

// variable used in my_strtok function
char *my_strtok_memory;


/// Length of the maximum initial segment
unsigned long my_strspn(const char *dest, const char *src) {
/* ---------------------------------------------------------------------------------------
 * param[in] dest    pointer to the null-terminated byte string to be analyzed
 * param[in] src     pointer to the null-terminated byte string that contains the characters to search for
 * return The length of the maximum initial segment that contains only characters from the null-terminated byte string pointed to by src.
 * ------------------------------------------------------------------------------------ */

	unsigned long matched_length = 0;

	int dest_idx = 0;
	int same_found = 0;
	
	while (*(dest+dest_idx) != 0) {
		int src_idx = 0;
		while(*(src+src_idx) != 0) {
			if (*(dest+dest_idx) == *(src+src_idx)) {
				same_found = 1;
				break;
			}
			src_idx++;
		}
		if (same_found) {
			dest_idx++;
			matched_length++;
			same_found = 0;
		}
		else break;
	}

	return matched_length;
}


/// Finds the next token in a byte string
char *my_strtok(char *str, const char *delim) {
/* ---------------------------------------------------------------------------------------
 * param[in] str    pointer to the null-terminated byte string to tokenize
 * param[in] delim         pointer to the null-terminated byte string to copy from
 * return Returns pointer to the beginning of the next token or a null pointer if there are no more tokens.
 * ------------------------------------------------------------------------------------ */
	
	// copy pointer in the initial call
	char *my_str;
	if (str) my_str = str;
	else if (my_strtok_memory) my_str = my_strtok_memory;
	else return (char*)0;
	int start_idx = -1;
	int end_idx = -1;
	
	int same_found = 0;
	int str_idx = 0;
	while (*(my_str+str_idx) != 0) {
		int delim_idx = 0;
		while(*(delim+delim_idx) != 0) {
			if (*(my_str+str_idx) == *(delim+delim_idx)) {
				same_found = 1;
				break;
			}
			// finding the start of the token
			if (start_idx == -1) start_idx = str_idx;
			delim_idx++;
		}
		// finding the end of the token
		if (start_idx != -1 && same_found) {
			end_idx = str_idx;
			break;
		}
		str_idx++;
	}

	// check if start_idx is assigned
	if (start_idx == -1)  return (char*)0;  // not found
	my_str = my_str + start_idx;

	// check if end_idx is assigned
	if (end_idx != -1) {
		*(my_str+end_idx) = 0;
		my_strtok_memory = my_str+end_idx+1;
	}
	else my_strtok_memory = (char*)0;

	return my_str;
}


/// String concatenation
void my_strcat(char **dest, const char *src) {
/* ---------------------------------------------------------------------------------------
 * param[in,out] dest    pointer to the null-terminated byte string to append to
 * param[in] src         pointer to the null-terminated byte string identifying delimiters
 * ------------------------------------------------------------------------------------ */

	int dest_length = 0;
	int src_length = 0;
	while (*(*dest+dest_length) != 0) dest_length++;
	while (*(src+src_length) != 0) src_length++;
	char *result = malloc((dest_length + src_length + 1) * sizeof(char));
	for (int i = 0; i < dest_length; i++)
		*(result+i) = *(*dest+i);
	for (int i = 0; i < src_length; i++)
		*(result+dest_length+i) = *(src+i);
	*(result+dest_length+src_length) = 0; // end null char
	*dest = result;
}


/// Substring matching
unsigned long my_strstr_match(const char *str, const char *substr, char **begin) {
/* ---------------------------------------------------------------------------------------
 * param[in] str         pointer to the null-terminated byte string to examine
 * param[in] substr      pointer to the null-terminated byte string to search for
 * param[out] begin      pointer to the beginning of the found substring or null pointer if not found
 * return The length of the found substring segment.
 * ------------------------------------------------------------------------------------ */
	*begin = (char*)0;
	unsigned long length = 0;
	int substr_found = 0;
	int str_pos = 0;
	while(*(str+str_pos) != 0) {
		if (substr_found) break;
		
		int i = 0;
		int substr_pos = 0;
		unsigned long length_count = 0;	
		while (1) {
			if (*(substr+substr_pos) == 0) {
				*begin = (char*) str+str_pos;
				substr_found = 1;
				length = length_count;
				break;
			}
			if (*(str+str_pos + i) == 0) break;
recheck:
			switch(*(substr+substr_pos)) {
				case '[':
					substr_pos++;
					while(*(str+str_pos+i) != *(substr+substr_pos)) {
						if (*(substr+substr_pos) == '^') goto recheck;
						else if (*(substr+substr_pos) == ']') goto notfound;
						substr_pos++;
					}
					// when matched word is found
					while (*(substr+substr_pos) != ']') substr_pos++;
					goto found;
				case '^':
					while(*(str+str_pos+i) != *(substr+substr_pos)) {
						if (*(substr+substr_pos) == ']') goto found;
						substr_pos++;
					}
					goto notfound;
				default:
					if (*(str+str_pos+i) == *(substr+substr_pos)) goto found;
					else goto notfound;
			}
notfound:
			break;
found:
			length_count++;
			i++;
			substr_pos++;
		}
		str_pos++;
	}
	
	return length;
}
