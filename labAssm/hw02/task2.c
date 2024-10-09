#include <stdio.h>

float matmul(float *A, float *B) {	
	float p[3];
	for (int i=0; i < 3; ++i) {
		p[i] = A[i][0]*B[0] + A[i][1]*B[1] + A[i][2]*B[2];
	}
	return p;
}


int main(int argc, char *argv[]) {
	float matB[3] = {1, 10, 20};
	float matA[3][3];
	printf("Enter a matrix of 3x3 elements.\n");
	printf("Input first row seperated by space:");
	scanf("%f %f %f", &matA[0][0], &matB[0][1], &matB[0][2]);
	printf("Input second row seperated by space:");
	scanf("%f %f %f", &matA[1][0], &matB[1][1], &matB[2][2]);
	printf("Input third row seperated by space:");
	scanf("%f %f %f", &matA[2][0], &matB[2][1], &matB[2][2]);
	float dot_p = matmul(matA, matB);
	printf("The dot product of the input matrix and [1, 10, 20] is %f\n", dot_p);
}
