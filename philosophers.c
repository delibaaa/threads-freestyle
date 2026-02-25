#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

sem_t forks[5];
sem_t available;
typedef struct {
  int id;
} args;

void *eat(void *argc) {
  args myArg = *(args *)argc;
  for (int i = 0; i < 3; i++) {
    sem_wait(&available);
    sem_wait(&(forks[myArg.id]));
    sem_wait(&(forks[(myArg.id + 1) % 5]));
    // eat
    printf("Philosopher N %d eat with forks n %d and %d\n ", (myArg.id),
           (myArg.id + 1) % 5);
    sem_post(&(forks[myArg.id]));
    sem_post(&(forks[(myArg.id + 1) % 5]));
    sem_post(&available);
  }
  return NULL;
}
int main() {
  sem_init(&available, 0, 2);
  pthread_t tid[5];
  args philosophers[5];
  for (int i = 0; i < 5; i++) {
    sem_init(&forks[i], 0, 1);
  }
  for (int i = 0; i < 5; i++) {
    philosophers[i].id = i;
    pthread_create(&tid[i], NULL, eat, &philosophers[i]);
  }
  for (int i = 0; i < 5; i++) {
    pthread_join(tid[i], NULL);
  }
}