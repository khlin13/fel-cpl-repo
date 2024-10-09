#include <stdio.h>

int main(void) {
	int total = 0;
	while(1) {
		printf("Enter a number you want to add:\n");
		int n;
		int s = scanf("%i", &n);
		if(s==0 || n==0) break;
		total += n;
		if (total > 25) {
			printf("The sum exceeds 25 and the previous sum is %d", total-n);
			break;
		}
		printf("The total sum of the numbers is %i.\n", total);
	};
	return 0;
}
