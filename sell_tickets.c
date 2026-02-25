#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
  int agent_id;
  int *num_tickets_to_sell;
  sem_t *lock;
} sellTicketsArgs;

void RandomSleep(int sec) { sleep(rand() % sec); }
// void sellTickets(int agent_id, int num_tickets_to_sell){
void *sellTickets(void *args_ptr) {
  sellTicketsArgs arg = *(sellTicketsArgs *)args_ptr;
  while (1) {
    sem_wait(arg.lock);  // Lock before checking tickets

    if (*(arg.num_tickets_to_sell) <= 0) {
      sem_post(arg.lock);  // Release lock before breaking
      break;
    }

    *(arg.num_tickets_to_sell) = *(arg.num_tickets_to_sell) - 1;
    printf("Agent %d sold a ticket. Remaining: %d\n", arg.agent_id,
           *(arg.num_tickets_to_sell));

    sem_post(arg.lock);  // Release lock after each sale
    RandomSleep(3);      // Optional: add some randomness between sales
  }

  printf("Agent %d all done\n", arg.agent_id);
  return NULL;
}

int main() {
  int num_agents = 5;
  int num_tickets = 15;
  sellTicketsArgs args[num_agents + 1];
  pthread_t thread_id[num_agents + 1];
  sem_t lock;
  sem_init(&lock, 0, 1);
  for (int i = 1; i <= num_agents; i++) {
    args[i].agent_id = i;
    args[i].num_tickets_to_sell = &num_tickets;
    args[i].lock = &lock;
    pthread_create(&thread_id[i], NULL, sellTickets, &args[i]);
  }
  for (int i = 1; i <= num_agents; i++) {
    pthread_join(thread_id[i], NULL);
  }
  return 0;
}
