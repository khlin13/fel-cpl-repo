#include <stdio.h>

int main() {
	char *operand1;
	char *operand2;
	char *operator;
	scanf("%s\n%s\n%s", operand1, operator, operand2);
	printf("%s\n", operand1);
	printf("%s\n", operator);
	printf("%s\n", operand2);
	return 0;
}
