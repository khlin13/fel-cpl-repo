#include <stdio.h>

void matmul(float *pointer, float A[3][3], float B[3]) {	
	for (int i=0; i < 3; ++i) {
		*(pointer+i) = A[i][0]*B[0] + A[i][1]*B[1] + A[i][2]*B[2];
	}
	printf("%f %f %f", *pointer, *(pointer+1), *(pointer+2));
}

int main(int argc, char *argv[]) {
	float matB[3] = {1, 10, 20};
	float matA[3][3];
	printf("Enter a matrix of 3x3 elements.\n");
	printf("Input first row seperated by space:");
	scanf("%f %f %f", &matA[0][0], &matA[0][1], &matA[0][2]);
	printf("Input second row seperated by space:");
	scanf("%f %f %f", &matA[1][0], &matA[1][1], &matA[2][2]);
	printf("Input third row seperated by space:");
	scanf("%f %f %f", &matA[2][0], &matA[2][1], &matA[2][2]);
	float mat_p[3];
        matmul(&(mat_p[0]), matA, matB); 
	printf("The dot product of the input matrix and [1, 10, 20] is [%f, %f, %f].\n", mat_p[0], mat_p[1], mat_p[2]);
}
