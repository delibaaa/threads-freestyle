#ifndef PARADIGMS_PROBLEMS_THREADS_SERVER_ROOM_SUPERVISOR_H_
#define PARADIGMS_PROBLEMS_THREADS_SERVER_ROOM_SUPERVISOR_H_
#include <stdbool.h>

void cookCook(int id);
void cookGetInLine(int cookId);
bool chefEvalCook(int chefId, int cookId);
void showDone();

#endif // PARADIGMS_PROBLEMS_THREADS_SERVER_ROOM_SUPERVISOR_H_
