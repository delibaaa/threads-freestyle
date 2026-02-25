#include <assert.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define NumClients 10

typedef struct {
  int numCones;
  int clientId;
} ClientArgs;

typedef struct {
  int totalCones;
} ManagerArgs;

typedef struct {
  sem_t managerLock;  // 1
  sem_t requested;    // 0
  sem_t inspected;    // 0
  bool passed;
} inspection;

typedef struct {
  sem_t lock;              // get key and then get number
  int lineNumber;          // get queue num
  sem_t requested;         // 0 to get to cashier
  sem_t done[NumClients];  // 0
} line;

line l;
inspection insp;

int completedClients = 0;

void RandomSleep(int sec) { sleep(rand() % sec); }

int getRandInt(int from, int to) { return rand() % (to - from + 1) + from; }

void *Clerk(void *args) {
  ClientArgs *clientArgs = (ClientArgs *)args;
  bool passed = false;

  printf("Clerk: Client %d requests %d cones\n", clientArgs->clientId,
         clientArgs->numCones);

  while (!passed) {
    sem_wait(&insp.managerLock);
    // make ice cream
    printf("Clerk: Making cone for Client %d\n", clientArgs->clientId);
    sem_post(&insp.requested);
    sem_wait(&insp.inspected);
    passed = insp.passed;
    if (!passed) {
      printf("Clerk: Cone for Client %d rejected, retrying\n",
             clientArgs->clientId);
    }
    sem_post(&insp.managerLock);
  }

  return NULL;
}

void *Client(void *args) {
  ClientArgs *arg = (ClientArgs *)(args);
  int numCones = arg->numCones;

  pthread_t clerkThreads[numCones];
  for (int i = 0; i < numCones; i++) {
    pthread_create(&clerkThreads[i], NULL, Clerk, arg);
  }

  for (int i = 0; i < numCones; i++) {
    pthread_join(clerkThreads[i], NULL);
  }

  sem_wait(&l.lock);
  int number = l.lineNumber;
  l.lineNumber++;
  sem_post(&l.lock);

  sem_post(&l.requested);
  sem_wait(&l.done[number]);

  printf("Client %d: Checking out\n", arg->clientId);

  __sync_fetch_and_add(&completedClients, 1);

  free(arg);
  return NULL;
}

void *Manager(void *args) {
  ManagerArgs *arg = (ManagerArgs *)(args);
  int total_inspected = 0;
  int total_approved = 0;

  while (total_approved < arg->totalCones) {
    sem_wait(&insp.requested);
    insp.passed = rand() % 2;
    if (insp.passed) {
      printf("Manager: Cone approved\n");
      total_approved++;
    } else {
      printf("Manager: Cone rejected\n");
    }
    total_inspected++;
    sem_post(&insp.inspected);
  }
  printf("Manager done, total number of inspected %d, approved %d\n",
         total_inspected, total_approved);
  free(arg);
  return NULL;
}

void *Cashier(void *_) {
  for (int i = 0; i < NumClients; i++) {
    sem_wait(&l.requested);
    sem_post(&l.done[i]);
    printf("Cashier: Client %d checked out\n", i);
  }
  return NULL;
}

int main() {
  srand(time(NULL));
  int totalCones = 0;
  pthread_t clientThreads[NumClients];
  pthread_t managerThread, cashierThread;


  sem_init(&insp.managerLock, 0, 1);
  sem_init(&insp.requested, 0, 0);
  sem_init(&insp.inspected, 0, 0);
  insp.passed = true;

  sem_init(&l.lock, 0, 1);
  sem_init(&l.requested, 0, 0);
  l.lineNumber = 0;

  for (int i = 0; i < NumClients; i++) {
    sem_init(&l.done[i], 0, 0);
  }

  for (int i = 0; i < NumClients; i++) {
    int numCones = getRandInt(1, 4);
    totalCones += numCones;

    ClientArgs *args = malloc(sizeof(ClientArgs));
    assert(args != NULL);
    args->clientId = i;
    args->numCones = numCones;

    pthread_create(&clientThreads[i], NULL, Client, args);
  }

  ManagerArgs *argForManager = malloc(sizeof(ManagerArgs));
  assert(argForManager != NULL);
  argForManager->totalCones = totalCones;
  pthread_create(&managerThread, NULL, Manager, argForManager);

  pthread_create(&cashierThread, NULL, Cashier, NULL);

  for (int i = 0; i < NumClients; i++) {
    pthread_join(clientThreads[i], NULL);
  }

  pthread_join(managerThread, NULL);
  pthread_join(cashierThread, NULL);

  printf("Total clients processed: %d\n", completedClients);

  // Destroy semaphores
  sem_destroy(&insp.managerLock);
  sem_destroy(&insp.requested);
  sem_destroy(&insp.inspected);
  sem_destroy(&l.lock);
  sem_destroy(&l.requested);
  for (int i = 0; i < NumClients; i++) {
    sem_destroy(&l.done[i]);
  }

  return 0;
}