#include <pthread.h>
#include <semaphore.h>

sem_t sem1, sem2;

void* thread1(void* arg) {
  sem_wait(&sem1);  // Blocks forever
  return NULL;
}

void* thread2(void* arg) {
  sem_wait(&sem2);  // Blocks forever
  return NULL;
}

int main() {
  pthread_t t1, t2;
  sem_init(&sem1, 0, 0);
  sem_init(&sem2, 0, 0);

  pthread_create(&t1, NULL, thread1, NULL);
  pthread_create(&t2, NULL, thread2, NULL);

  return 0;
}