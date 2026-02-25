#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUMRACERS 10
void RandomSleep(int sec) { sleep(rand() % sec); }

typedef struct {
  int id;
  int *place;
  sem_t *sem;
} argsForRacer;

void *racer(void *args) {
  argsForRacer *myarg = (argsForRacer *)args;
  RandomSleep(3);
  sem_wait(myarg->sem);
  (*myarg->place)++;
  printf("%d gotttt %d placeeee\n ", myarg->id, *myarg->place);
  sem_post(myarg->sem);
}
int main() {
  printf("Hello broski \n");
  sem_t *sem = malloc(sizeof(sem_t));
  sem_init(sem, 0, 1);
  int place = 1;
  pthread_t racers[NUMRACERS];
  for (int i = 0; i < NUMRACERS; i++) {
    argsForRacer *args = malloc(sizeof(argsForRacer));
    printf("%d lesgoooo\n ", i);
    args->place = &place;
    args->id = i;
    args->sem = sem;
    pthread_create(&racers[i], NULL, racer, args);
  }
  for (int i = 0; i < NUMRACERS; i++) {
    pthread_join(racers[i], NULL);
  }
}