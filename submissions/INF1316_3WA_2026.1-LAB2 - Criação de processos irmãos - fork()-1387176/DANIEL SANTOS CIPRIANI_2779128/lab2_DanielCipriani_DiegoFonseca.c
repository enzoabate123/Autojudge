#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  int n = 1;
  pid_t pid_f1, pid_f2, pid_f3;

  // primeiro processo filho
  pid_f1 = fork();
  if (pid_f1 == 0) {
    for (int i = 0; i < 1000; i++) {
      n += 1;
    }
    printf("processo filho1: pid=%d, n=%d\n", getpid(), n);
    exit(0);
  }

  // segundo processo filho
  pid_f2 = fork();
  if (pid_f2 == 0) {
    for (int i = 0; i < 1000; i++) {
      n += 10;
    }
    printf("processo filho2: pid=%d, n=%d\n", getpid(), n);
    exit(0);
  }

  // terceiro processo filho
  pid_f3 = fork();
  if (pid_f3 == 0) {
    for (int i = 0; i < 1000; i++) {
      n += 100;
    }
    printf("processo filho3: pid=%d, n=%d\n", getpid(), n);
    exit(0);
  }

  wait(NULL);
  wait(NULL);
  wait(NULL);

  return 0;
}