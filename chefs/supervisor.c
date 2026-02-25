#include "supervisor.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void RandSleep() {
  sleep(rand() % 5);
}

void cookCook(int id){
  printf("Cook %d start cooking.\n",id);
  RandSleep();
  printf("Cook %d finished cooking.\n",id);
}

void cookGetInLine(int cookId){
   printf("Cook %d got in line.\n",cookId);
}

bool chefEvalCook(int chefId, int cookId){
  printf("Chef %d start evaluating cookd %d.\n", chefId, cookId);
  RandSleep();
  bool ans = rand() % 2;
  if(ans)
    printf("Chef %d evaluated cookd %d GOOD.\n", chefId, cookId);
  else
    printf("Chef %d evaluated cookd %d BAD.\n", chefId, cookId);
}

void showDone(){
  printf("SHOW DONE\n");
}
