#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int n = 1;
  int status;
  pid_t pid_filho = fork();

  // pai
  if (pid_filho > 0) {
    for (int i = 0; i < 1000; ++i) {
      n += 1;
      printf("Processo pai: pid = %d, n=%d\n", getpid(), n);
    }

    waitpid(pid_filho, &status, 0);

    // filho
  } else if (pid_filho == 0) {
    pid_t pid_neto = fork();

    if (pid_neto > 0) {
      for (int i = 0; i < 1000; i++) {
        n += 10;
        printf("Processo filho: pid = %d, n=%d\n", getpid(), n);
      }

      waitpid(pid_neto, &status, 0);

      // neto
    } else if (pid_neto == 0) {
      for (int i = 0; i < 1000; i++) {
        n += 100;
        printf("Processo neto: pid = %d, n=%d\n", getpid(), n);
      }
    }
  }
  return 0;
}
