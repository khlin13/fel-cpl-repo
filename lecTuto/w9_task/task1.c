#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int a;
	float b;
	char c;
} args_t;

void* myThreadFunction(void *arguments){
	args_t arg = *((args_t*) arguments);
	fprintf(stderr, "Thread running. I am thread: %d\n", arg.a);
//	fprintf(stderr, "I am Main Thread.\n");
	return NULL;
}

int main() {
	pthread_t thread[3];
	args_t arg;
	arg.a = 4;
	arg.b = 1.2;
	arg.c = 'k';

	for (int i = 0; i < 3; i++) {
		pthread_create(&thread[i], NULL, myThreadFunction, (void*)&arg);
	}
	
	for (int i = 0; i < 3; i++) {
		pthread_join(thread[i], NULL); 
	}
	return 0;
}
