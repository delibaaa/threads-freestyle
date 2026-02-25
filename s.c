#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
sem_t myLock;
int numAgents = 10;
int numTickets = 20;
int ticketsLeft;

typedef struct {
  int id;
} agentArgs;

void RandomSleep(int sec) { sleep(rand() % sec); }

void *sellTickets(void *args_ptr) {
  agentArgs arg = *(agentArgs *)args_ptr;
  while (ticketsLeft > 0) {
    sem_wait(&myLock);
    ticketsLeft--;
    printf("Agent N %d sold a ticket, current tickets - %d\n", arg.id,
           ticketsLeft);
    sem_post(&myLock);
    RandomSleep(3);
  }
  return NULL;
}

int main() {
  agentArgs *agentArg = malloc(numAgents * sizeof(agentArgs));
  pthread_t *agents = malloc(numAgents * sizeof(pthread_t));
  ticketsLeft = numTickets;
  sem_init(&myLock, 0, 1);

  for (int i = 0; i < numAgents; i++) {
    agentArg[i].id = i;
    pthread_create(&agents[i], NULL, sellTickets, &agentArg[i]);
  }

  for (int i = 0; i < numAgents; i++) {
    pthread_join(agents[i], NULL);
  }

  return 0;
}