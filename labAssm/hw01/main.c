#include <stdio.h>

int gcd(int *x, int *y) {
	int a = (*x <= *y) ? *x:*y;  //min
	int b = (*x >= *y) ? *x:*y;  //max
	int r = b%a;
	if (r!=0) {
		b = a; a = r;
		return gcd(&b,&a);
	}
	else return a;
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
	else {
		int gcd_ = gcd(&n, &d);
		printf("%d / %d\n", n/gcd_, d/gcd_);
	}
	return 0;
}
