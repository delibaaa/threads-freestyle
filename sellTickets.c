#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
  int id;
  int *ticketsLeft;
  sem_t *lock;
  pthread_mutex_t *mutex;
} agentArgs;

void RandomSleep(int sec) { sleep(rand() % sec); }

void *sellTickets(void *args_ptr) {
  agentArgs arg = *(agentArgs *)args_ptr;
  while (1) {
    pthread_mutex_lock(arg.mutex);
    if (*(arg.ticketsLeft) <= 0) {
      pthread_mutex_unlock(arg.mutex);
      break;
    }
    *(arg.ticketsLeft) = *(arg.ticketsLeft) - 1;
    printf("Agent N %d sold a ticket, current tickets - %d\n", arg.id,
           *(arg.ticketsLeft));
    pthread_mutex_unlock(arg.mutex);
    RandomSleep(3);
  }
  return NULL;
}

int main() {
  int numAgents = 10;
  int numTickets = 20;
  agentArgs *agentArg = malloc(numAgents * sizeof(agentArgs));
  pthread_t *agents = malloc(numAgents * sizeof(pthread_t));
  sem_t myLock;

  sem_init(&myLock, 0, 1);
  pthread_mutex_t m;
  pthread_mutex_init(&m, 0);

  for (int i = 0; i < numAgents; i++) {
    agentArg[i].id = i;
    agentArg[i].lock = &myLock;
    agentArg[i].ticketsLeft = &numTickets;
    agentArg[i].mutex = &m;
    pthread_create(&agents[i], NULL, sellTickets, &agentArg[i]);
  }

  for (int i = 0; i < numAgents; i++) {
    pthread_join(agents[i], NULL);
  }

  return 0;
}