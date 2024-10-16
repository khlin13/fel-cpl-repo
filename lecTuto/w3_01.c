// to test double pointers

#include <stdio.h>
#include <stdlib.h>

void increment() {
	int *a;
	a = (int*)malloc(1000000);
	printf("%li\n", sizeof(a));
}

int main(int argc, char *argv[]) {
	int *b = 0;
	increment(b);
}
