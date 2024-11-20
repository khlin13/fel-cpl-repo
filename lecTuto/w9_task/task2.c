#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

pthread_mutex_t lock;
int someVariable = 20;

void* ThreadFunction(void* arguments)
{
	int id = *((int*)arguments);
	//if multiple threads reach here, 
	//only one will pass and the others will wait until it is unlocked, 
	//then the next will go
	pthread_mutex_lock(&lock); 	
	someVariable = id;
	fprintf(stderr, "start: Th: %d, Var: %d\n", id, someVariable);
	for (int i = 0; i < 100000000; i++){};
	fprintf(stderr, "end: Th: %d, Var: %d\n", id, someVariable);
	pthread_mutex_unlock(&lock);
	return NULL;
}

int main() {
	pthread_t thread[3];
	int ids[3];
	for (int i = 0; i < 3; i++) {
		ids[i] = i;
		pthread_create(&thread[i], NULL, ThreadFunction, (void*)&ids[i]);
	}
	
	for (int i = 0; i < 3; i++) {
		pthread_join(thread[i], NULL); 
	}
	return 0;
}
