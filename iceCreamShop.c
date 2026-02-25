#include <assert.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_CUSTOMERS 4

int getRandInt(int from, int to) { return rand() % (to - from + 1) + from; }

typedef struct {
  int id;
  int numCones;
  pthread_cond_t* condMain;
  pthread_mutex_t* lock;
  int* approvedCustomers;
} CustomerArgs;

// Global variables for line management
int lineNumber = 0;    // Total number taken
int passedNumber = 0;  // Number of clerks approved
pthread_mutex_t lineLock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
  int id;
  pthread_cond_t* cond;
  pthread_mutex_t* lock;
  int* currNum;
  int lineTicket;  // Each clerk's line number
} ClerkArgs;

typedef struct {
  pthread_mutex_t* managerLock;
  pthread_cond_t* managerCond;
  bool busy;
} ManagerArgs;

ManagerArgs Manager;

void randomSleep(int sec) { sleep(rand() % sec); }

void* manager(void* manager_arg) {
  printf("Shop opened - Manager ready to approve clerks\n");
  while (1) {
    pthread_mutex_lock(Manager.managerLock);
    if (lineNumber - passedNumber > 0) {
      passedNumber++;
      printf("Manager approved clerk number %d\n", passedNumber);
      pthread_cond_broadcast(Manager.managerCond);
    }
    pthread_mutex_unlock(Manager.managerLock);
    if (lineNumber == passedNumber && lineNumber > 0) {
      break;  // All clerks approved
    }
  }
  return NULL;
}

void* clerk(void* args_ptr) {
  ClerkArgs* arg = (ClerkArgs*)args_ptr;

  // Get line number
  pthread_mutex_lock(&lineLock);
  lineNumber++;
  arg->lineTicket = lineNumber;
  printf("Clerk for Customer %d got line number %d\n", arg->id,
         arg->lineTicket);
  pthread_mutex_unlock(&lineLock);

  // Wait for manager approval
  pthread_mutex_lock(Manager.managerLock);
  while (arg->lineTicket > passedNumber) {
    printf("Clerk for Customer %d (ticket %d) waiting for approval\n", arg->id,
           arg->lineTicket);
    pthread_cond_wait(Manager.managerCond, Manager.managerLock);
  }
  pthread_mutex_unlock(Manager.managerLock);

  // Make ice cream after approval
  pthread_mutex_lock(arg->lock);
  printf("Clerk %d (ticket %d) made one ice cream for Customer %d\n",
         arg->lineTicket, arg->lineTicket, arg->id);
  (*arg->currNum)++;
  pthread_cond_signal(arg->cond);
  pthread_mutex_unlock(arg->lock);

  return NULL;
}

void* customer(void* args_ptr) {
  CustomerArgs* arg = (CustomerArgs*)args_ptr;
  int numCones = arg->numCones;
  int id = arg->id;

  printf("Customer %d ordered %d cones.\n", id, numCones);

  pthread_mutex_t lock;
  pthread_cond_t cond;
  pthread_mutex_init(&lock, NULL);
  pthread_cond_init(&cond, NULL);

  int completedCones = 0;

  pthread_t* clerkThreads = malloc(numCones * sizeof(pthread_t));
  ClerkArgs* clerkArgs = malloc(numCones * sizeof(ClerkArgs));

  for (int i = 0; i < numCones; i++) {
    clerkArgs[i].id = id;
    clerkArgs[i].cond = &cond;
    clerkArgs[i].lock = &lock;
    clerkArgs[i].currNum = &completedCones;
    pthread_create(&clerkThreads[i], NULL, clerk, &clerkArgs[i]);
  }

  pthread_mutex_lock(&lock);
  while (completedCones < numCones) {
    pthread_cond_wait(&cond, &lock);
  }
  pthread_mutex_unlock(&lock);

  printf("Customer %d received all %d ice cream cones.\n", id, numCones);

  pthread_mutex_lock(arg->lock);
  *(arg->approvedCustomers) = *(arg->approvedCustomers) + 1;
  pthread_cond_signal(arg->condMain);
  pthread_mutex_unlock(arg->lock);

  free(clerkThreads);
  free(clerkArgs);
  return NULL;
}

int main() {
  srand(time(NULL));

  pthread_t customers[NUM_CUSTOMERS];
  CustomerArgs customerArgs[NUM_CUSTOMERS];
  pthread_t tmanager;

  pthread_mutex_t managerLock;
  pthread_cond_t managerCond;
  pthread_mutex_init(&managerLock, NULL);
  pthread_cond_init(&managerCond, NULL);
  Manager.managerLock = &managerLock;
  Manager.managerCond = &managerCond;
  Manager.busy = false;

  pthread_create(&tmanager, NULL, manager, NULL);

  int approvedCustomers = 0;
  pthread_cond_t condMain;
  pthread_mutex_t mutexMain;
  pthread_mutex_t lock;
  pthread_mutex_init(&mutexMain, NULL);
  pthread_mutex_init(&lock, NULL);
  pthread_cond_init(&condMain, NULL);

  for (int i = 0; i < NUM_CUSTOMERS; i++) {
    int numCones = getRandInt(1, 4);
    customerArgs[i].id = i;
    customerArgs[i].numCones = numCones;
    customerArgs[i].condMain = &condMain;
    customerArgs[i].lock = &lock;
    customerArgs[i].approvedCustomers = &approvedCustomers;
    pthread_create(&customers[i], NULL, customer, &customerArgs[i]);
  }
  pthread_mutex_lock(&mutexMain);
  while (approvedCustomers < NUM_CUSTOMERS) {
    pthread_cond_wait(&condMain, &mutexMain);
  }
  pthread_mutex_unlock(&mutexMain);

  pthread_join(tmanager, NULL);
  printf("THE END\n");
  return 0;
}