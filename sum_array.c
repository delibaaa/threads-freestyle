#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
typedef struct
{
	int id;
	int *arr;
} args;

void *sumOfSubArr(void *arg)
{
	int localSum = 0;
	args argForSum = *(args *)arg;
	for (int i = 0; i < 5; i++)
	{
		localSum += argForSum.arr[argForSum.id * 5 + i];
	}
	/*  								BETTER
	int *sumPtr = malloc(sizeof(int));
	*sumPtr = localSum;
	return (void *)sumPtr;

	*/
	pthread_exit((void *)(localSum));
}

int main()
{
	int myArray[50];
	int total = 0;
	int realSum = 0;
	pthread_mutex_t lock;
	pthread_mutex_init(&lock, NULL);
	for (int i = 0; i < 50; i++)
	{
		myArray[i] = i + 1;
		realSum += i + 1;
	}
	printf("realsum is %d\n", realSum);
	int count = 10;
	pthread_t tid[10];
	int sum = 0;
	for (int i = 0; i < count; i++)
	{
		args *argForSum = malloc(sizeof(args));
		argForSum->arr = myArray;
		argForSum->id = i;
		pthread_create(&tid[i], NULL, sumOfSubArr, argForSum);
	}

	/*                                    WITH STACK
	args argForSum[10];
	for (int i = 0; i < count; i++)
	{
		argForSum[i].arr = myArray;
		argForSum[i].id = i;
		pthread_create(&tid[i], NULL, sumOfSubArr, &argForSum[i]);
	}
	*/

	/*							TO CORRECT WARNINGS
	int *s = NULL;
		// Directly store the returned value in s without using void**
		pthread_join(tid[i], (void **)&s);  // Cast the returned void* to int* directly

		printf("%d sum is %d\n", i, *s);
		sum += *s;
		sul zemot komentartan ertad!!!!!!



	*/
	int s = 0;
	for (int i = 0; i < count; i++)
	{
		pthread_join(tid[i], &s);
		sum += (int)s;
	}
	printf("calculated sum: %d\n", sum);
	return 0;
}