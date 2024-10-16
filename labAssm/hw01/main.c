#include <stdio.h>

int gcd(int x, int y) {
	int r = y%x;
	if (r!=0) {
		y = x; x = r;
		return gcd(x,y);
	}
	else return x;
}

int main(void) {
	// The task is to read the fractions input by user and return it in the simplified form
	int n, d;
	scanf("%i / %i", &n, &d);
	if (d == 0) {
		printf("Error\n");
		return 1;
	}
	else if (n == 0) printf("0\n"); 
	else if (d == 1) printf("%i\n", n);
	else {
		int gcd_ = gcd(n, d);
		printf("%d / %d\n", n/gcd_, d/gcd_);
	}
	return 0;
}
