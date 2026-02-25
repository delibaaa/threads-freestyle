#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>

int buffers[8];
sem_t empty;
sem_t full;
void *Reader(void *buf)
{
	for (int i = 0; i < 40; i++)
	{
		sem_wait(&full);
		printf("%d ", buffers[i % 8]);
		sem_post(&empty);
	}
	printf("\n");
	return NULL;
}

void *Writer(void *buf)
{
	for (int i = 0; i < 40; i++)
	{
		sem_wait(&empty);
		buffers[i % 8] = i;
		sem_post(&full);
	}
	return NULL;
}

int main()
{
	pthread_t reader;
	pthread_t writer;
	sem_init(&empty, 0, 8);
	sem_init(&full, 0, 0);
	pthread_create(&writer, NULL, Writer, NULL);
	pthread_create(&reader, NULL, Reader, NULL);
	pthread_join(writer, NULL);
	pthread_join(reader, NULL);

	return 0;
}