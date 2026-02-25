#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define INT_NUM 100

pthread_mutex_t addEven;
pthread_mutex_t addOdd;

void RandomSleep(int sec) { sleep(rand() % sec); }

void *printEven(void *smth) {
  for (int i = 0; i < INT_NUM; i += 2) {
    pthread_mutex_lock(&addOdd);
    // RandomSleep(5);
    printf("%d\n", i);
    pthread_mutex_unlock(&addEven);
  }
  return NULL;
}
void *printOdd(void *smth) {
  // RandomSleep(3);
  for (int i = 1; i < INT_NUM; i += 2) {
    pthread_mutex_lock(&addEven);
    // RandomSleep(4);
    printf("%d\n", i);
    pthread_mutex_unlock(&addOdd);
  }
  return NULL;
}

int main() {
  pthread_t even;
  pthread_t odd;
  pthread_mutex_init(&addEven, NULL);
  pthread_mutex_init(&addOdd, NULL);
  pthread_mutex_lock(&addEven);
  pthread_create(&even, NULL, printEven, NULL);
  pthread_create(&odd, NULL, printOdd, NULL);
  pthread_join(even, NULL);
  pthread_join(odd, NULL);
  return 0;
}