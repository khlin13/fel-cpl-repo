#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

int nProducerThreads = 3;
int nConsumerThreads = 2;
int nBufferThreads = 10;
int maximum = 0;

pthread_mutex_t buffer_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t buffer_not_empty = PTHREAD_COND_INITIALIZER;
pthread_cond_t buffer_not_full = PTHREAD_COND_INITIALIZER;
int *arr;
int *Buffer;


int is_prime(int num)  // yes=1, no=0
{
	if (num <= 1) return 0;
	if (num % 2 == 0 && num > 2) return 0;
	for(int i = 3; i < floor(sqrt(num)); i+= 2)
	{
	    if (num % i == 0)
	        return 0;
	}
	return 1;
}

void* producer(void* arguments)
{
	int i = 0;
	while (i < nBufferThreads) {
		while (pthread_mutex_trylock(Buffer[i]) != 0) i++;
		if (i == nBufferThreads) {sleep(1); i = 0;}
		Buffer[i] = rand() % 1000000;
	}
	pthread_mutex_unlock(&lock);
	return NULL;
}

void* consumer(void* arguments)
{
	int i = 0;
	while (i < nBufferThreads) {
		while (pthread_mutex_trylock(Buffer[i]) != 0) i++;
		if (i == nBufferThreads) {
			sleep(1);
			i = 0;
		}
		if (is_prime(Buffer[i]))
			fprintf(stderr, "Prime Found: %i\n", Buffer[i]);
	}
	pthread_mutex_unlock(&lock);
	return NULL;
}


int main(int argc, char **argv) {
	srand(time(0));
	pthread_t prod_thread[nProducerThreads];
	pthread_t cons_thread[nConsumerThreads];
	Buffer = (int*) malloc(nBufferThreads * sizeof(int));

	printf("Creating Threads ...\n");
	for (int i = 0; i < nProducerThreads; i++) {
		pthread_create(&prod_thread[i], NULL, producer, NULL);
	}
	for (int i = 0; i < nConsumerThreads; i++) {
		pthread_create(&prod_thread[i], NULL, consumer, NULL);
	}
	
	for (int i = 0; i < nProducerThreads; i++) {
		pthread_join(prod_thread[i], NULL); 
	}
	for (int i = 0; i < nConsumerThreads; i++) {
		pthread_join(cons_thread[i], NULL); 
	}
	return 0;
}
