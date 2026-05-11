#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int status;

  int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | S_IRUSR | S_IWUSR);
  if (shmid < 0) {
    perror("Erro no shmget");
    exit(1);
  }

  int *n = (int *)shmat(shmid, NULL, 0);
  *n = 1;

  if (fork() == 0) {
    for (int i = 0; i < 1000; i++) {
      (*n)++;
    }
    printf("Processo filho1: pid = %d, n=%d\n", getpid(), *n);
    exit(0);
  }

  if (fork() == 0) {
    for (int i = 0; i < 1000; i++) {
      (*n) += 10;
    }
    printf("Processo filho2: pid = %d, n=%d\n", getpid(), *n);
    exit(0);
  }

  if (fork() == 0) {
    for (int i = 0; i < 1000; i++) {
      (*n) += 100;
    }
    printf("Processo filho3: pid = %d, n=%d\n", getpid(), *n);
    exit(0);
  }

  for (int i = 0; i < 3; i++) {
    wait(&status);
  }

  printf("\nValor final de n: %d\n", *n);

  shmdt(n);
  shmctl(shmid, IPC_RMID, 0);

  return 0;
}
