#include <stdio.h>

int main(void) {
	int total = 0;
	while(1) {
		printf("Enter a number you want to add:\n");
		int n;
		int s = scanf("%i", &n);
		if(s==0 || n==0) break;
		total += n;
		printf("The total sum of the numbers is %i.\n", total);
	};
}
