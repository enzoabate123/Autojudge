#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int n = 1;
  int status;
  pid_t pid_filho1 = fork();
  if (pid_filho1 == 0) {
    for (int i = 0; i < 1000; i++) {
      n++;
      printf("Processo filho1: pid = %d, n=%d\n", getpid(), n);
    }
    exit(0);
  }
  pid_t pid_filho2 = fork();
  if (pid_filho2 == 0) {
    for (int i = 0; i < 1000; i++) {
      n += 10;
      printf("Processo filho2: pid = %d, n=%d\n", getpid(), n);
    }
    exit(0);
  }

  pid_t pid_filho3 = fork();
  if (pid_filho3 == 0) {
    for (int i = 0; i < 1000; i++) {
      n += 100;
      printf("Processo filho3: pid = %d, n=%d\n", getpid(), n);
    }
    exit(0);
  }

  waitpid(-1, &status, 0);

  return 0;
}
