#include <stdio.h>

float dot_product(float *A, float *B) {	
	float dot_p = 0;
	for (int i=0; i < 3; ++i) {
		dot_p = dot_p + A[i]*B[i];
	};
	return dot_p;
}


int main(int argc, char *argv[]) {
	float matA[3] = {1, 10, 20};
	float matB[3];
	printf("Enter a matrix of 3 elements. Seperate elements by a single space.\n");
	scanf("%f %f %f", &matB[0], &matB[1], &matB[2]);
	printf("%i\n", (int)*matB);
	float dot_p = dot_product(matA, matB);
	printf("The dot product of the input matrix and [1, 10, 20] is %f\n", dot_p);
}
