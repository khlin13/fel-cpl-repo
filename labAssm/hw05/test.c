#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "my_string.h"

int main(int argc, char *argv[]) {
	// testing for strspn()
	printf("Testing my_strspn ...\n***\n");
	const char* string = "abcde312$#@";
	const char* low_alpha = "qwertyuiopasdfghjklzxcvbnm";
	printf("result: %lu\n", my_strspn(string, low_alpha));
	assert(my_strspn(string, low_alpha) == strspn(string, low_alpha));	
	printf("Test [my_strspn]: passed!\n");
	printf("---------------------------------------------------\n");

	// testing for strtok()
	printf("Testing my_strtok ...\n***\n");
	char str1[] = "A bird came down the walk";
	char my_str1[] = "A bird came down the walk";
	char *token = strtok(str1, " ");
	char *my_token = my_strtok(my_str1, " ");
	while (token != NULL && my_token != NULL) {
		printf("strtok[string.h]: %s\t\t; ", token);
		printf("my_strtok: %s\n", my_token);
		token = strtok(NULL, " ");
		my_token = my_strtok(NULL, " ");
	}
	printf("---------------------------------------------------\n\n");

	// testing for strcat()
	printf("Testing my_strcat ...\n***\n");
	char str2[100] = "Reference test for strcat is ... ";
	char *my_str2 = "Test for my_strcat is ... ";
	char *cat_str = "running well.";
	strcat(str2, cat_str);
	printf("%s\n", str2);
	my_strcat(&my_str2, cat_str);
	printf("%s\n", my_str2);
	free(my_str2);
	printf("---------------------------------------------------\n\n");

	// testing for strstr_match()
	printf("Testing my_strstr_match ...\n***\n");
	const char* str3 = "A bird came down the walk";
	const char* substr = "down";
	char* begin;
	unsigned long length = my_strstr_match(str3, substr, &begin);
	printf("length: %ld\n", length);
	if (length == 0) printf("Error: The substring is not found\n");
	else printf("Found substring: %s\n", begin);
	
	const char* str4 = "Go and Help Alex";
	const char* substr2 = "H[aet]lp Alex";
	const char* substr3 = "Help A[^ehp]ex";
	const char* substr4 = "Help A[^alm]ex";
	const char* substr5 = "adjvoiw";
	printf("Source string: %s\n", str4);
	printf("Testing substr: %s\n", substr2);
	length = my_strstr_match(str4, substr2, &begin);
	printf("length: %ld\n", length);
	if (length == 0) printf("Error: The substring is not found\n");
	printf("Found substring: %s\n", begin);
	
	printf("Testing substr: %s\n", substr3);
	length = my_strstr_match(str4, substr3, &begin);
	printf("length: %ld\n", length);
	if (length == 0) printf("Error: The substring is not found\n");
	printf("Found substring: %s\n", begin);
	
	printf("Testing substr: %s\n", substr4);
	length = my_strstr_match(str4, substr4, &begin);
	printf("length: %ld\n", length);
	if (length == 0) printf("Error: The substring is not found\n");
	printf("Found substring: %s\n", begin);
	
	printf("Testing substr: %s\n", substr5);
	length = my_strstr_match(str4, substr5, &begin);
	printf("length: %ld\n", length);
	if (length == 0) printf("Error: The substring is not found\n");
	printf("Found substring: %s\n", begin);
	
	printf("---------------------------------------------------\n\n");

	return 0;
}
