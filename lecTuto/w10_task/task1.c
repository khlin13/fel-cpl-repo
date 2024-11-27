#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

pthread_mutex_t lock;
int maximum = 0;
int *arr;

void* ThreadFunction(void* arguments)
{
	int id = *((int*)arguments);
	printf("Running Threads %02d ...\n", id);
	//if multiple threads reach here, 
	//only one will pass and the others will wait until it is unlocked, 
	//then the next will go
	if (arr[id] > maximum) {
		while (pthread_mutex_trylock(&lock) != 0) {
			sleep(1);
		}
		maximum = arr[id];
		pthread_mutex_unlock(&lock);
	}
	fprintf(stderr, "end: Th: %d, Var: %d\n", id, maximum);
	return NULL;
}

int main(int argc, char **argv) {
	srand(time(0));
	int num_thread = atoi(argv[1]);
	pthread_t thread[num_thread];
	arr = (int*) malloc(num_thread * sizeof(int));
	for (int i=0; i<num_thread; i++) {
		arr[i] = rand() % 90 + 10;
		printf("%d\n", arr[i]);
	}
	int ids[num_thread];
	printf("Creating Threads ...\n");
	for (int i = 0; i < num_thread; i++) {
		ids[i] = i;
		pthread_create(&thread[i], NULL, ThreadFunction, (void*)&ids[i]);
	}
	
	for (int i = 0; i < num_thread; i++) {
		pthread_join(thread[i], NULL); 
	}
	return 0;
}
