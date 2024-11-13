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
	printf("---------------------------------------------------\n\n");

	// testing for strstr_match()
	printf("Testing my_strstr_match ...\n***\n");
	const char* str3 = "A bird came down the walk";
	const char* substr = "down";
	char* begin;
	unsigned long length = my_strstr_match(str3, substr, &begin);
	printf("Found substring: %s\n", begin);
	printf("length: %ld\n", length);
	printf("---------------------------------------------------\n\n");
	

	return 0;
}
