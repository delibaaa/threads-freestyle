#include "maintenance.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(0));
  printf("\n\nSTART 1.\n\n");
  show(1);
  printf("\n\nSTART 2.\n\n");
  show(4);
  printf("\n\nSTART 3.\n\n");
  show(10);

  return 0;
}
