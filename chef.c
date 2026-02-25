#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <string.h>

#include "maintenance.h"
#include "supervisor.h"

typedef struct {
  int left;
  int total;
  pthread_cond_t cond;
  pthread_mutex_t mut;
} bar;

typedef struct {
  int* que;
  int total;
  int endid;
  int startid;
  pthread_mutex_t IdLock;
  sem_t inLine;
  bar* b;
  sem_t waitSem;

  pthread_cond_t quecond;
  pthread_mutex_t quecondmut;
} commonArg;

bool barminus(bar* b) {
  pthread_mutex_lock(&b->mut);
  b->left--;
  if (b->left == 0) {
    b->left = b->total;
    pthread_cond_broadcast(&b->cond);
    pthread_mutex_unlock(&b->mut);
    return 1;
  }
  return 0;
}

typedef struct {
  int id;
  int cookId;
  bool ans;
  commonArg* comm;
} chefArg;

typedef struct {
  int id;
  commonArg* comm;
} cookArg;

void* chefT(void* arg) {
  chefArg* ck = (chefArg*)arg;
  int id = ck->id;
  commonArg* cm = ck->comm;
  for (int i = 0; i < cm->total; i++) {
    sem_wait(&cm->inLine);

    pthread_mutex_lock(&cm->IdLock);
    int cookId = cm->que[cm->startid];
    pthread_mutex_unlock(&cm->IdLock);

    bool ans = chefEvalCook(id, cookId);

    if (barminus(cm->b))
      ;
    else
      pthread_cond_wait(&(cm->b)->cond, &(cm->b)->mut);
    pthread_mutex_unlock(&(cm->b)->mut);

    sem_post(&cm->waitSem);
  }
  return NULL;
}

void* cookT(void* arg) {
  cookArg* ck = (cookArg*)arg;
  int id = ck->id;
  commonArg* cm = ck->comm;
  cookCook(id);
  pthread_mutex_lock(&cm->IdLock);
  int myid = cm->endid;
  cm->que[cm->endid++] = id;
  pthread_mutex_unlock(&cm->IdLock);
  cookGetInLine(id);
  while (true) {
    pthread_mutex_lock(&cm->IdLock);
    if (cm->startid == myid) {
      pthread_mutex_unlock(&cm->IdLock);
      break;
    }
    pthread_mutex_unlock(&cm->IdLock);

    pthread_mutex_lock(&cm->quecondmut);
    pthread_cond_wait(&cm->quecond, &cm->quecondmut);
    pthread_mutex_unlock(&cm->quecondmut);
  }

  for (int i = 0; i < 3; i++) sem_post(&cm->inLine);
  for (int i = 0; i < 3; i++) sem_wait(&cm->waitSem);

  pthread_mutex_lock(&cm->IdLock);
  cm->startid++;
  pthread_mutex_unlock(&cm->IdLock);

  pthread_cond_broadcast(&cm->quecond);

  return NULL;
}

void barinit(bar* b) {
  pthread_mutex_t mut;
  pthread_mutex_init(&mut, 0);
  pthread_cond_t cond;
  pthread_cond_init(&cond, 0);
  b->cond = cond;
  b->mut = mut;
  b->left = 3;
  b->total = 3;
}

void show(int numCooks) {
  pthread_t cookt[1000];
  pthread_t cheft[3];
  cookArg cooktargs[1000];
  chefArg cheftargs[3];
  int que[numCooks];

  pthread_mutex_t IdLock;
  pthread_mutex_init(&IdLock, 0);
  sem_t inLine;
  sem_init(&inLine, 0, 0);
  bar b;
  barinit(&b);
  sem_t waitSem;
  sem_init(&waitSem, 0, 0);
  pthread_cond_t quecond;
  pthread_cond_init(&quecond, 0);
  pthread_mutex_t quecondmut;
  pthread_mutex_init(&quecondmut, 0);

  commonArg cm = {.que = que,
                  .total = numCooks,
                  .endid = 0,
                  .startid = 0,
                  .inLine = inLine,
                  .IdLock = IdLock,
                  .b = &b,
                  .waitSem = waitSem,
                  .quecond = quecond,
                  .quecondmut = quecondmut};

  for (int i = 0; i < 3; i++) {
    chefArg c = {.id = i, .comm = &cm};
    cheftargs[i] = c;
    pthread_create(&cheft[i], 0, chefT, &cheftargs[i]);
  }

  for (int i = 0; i < numCooks; i++) {
    cookArg c = {.id = i, .comm = &cm};
    cooktargs[i] = c;
    pthread_create(&cookt[i], 0, cookT, &cooktargs[i]);
  }

  for (int i = 0; i < 3; i++) pthread_join(cheft[i], NULL);
  for (int i = 0; i < numCooks; i++) pthread_join(cookt[i], NULL);

  showDone();
}