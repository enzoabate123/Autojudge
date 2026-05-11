#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  int n = 1;
  pid_t pid_filho, pid_neto;
  pid_filho = fork();

  if (pid_filho < 0) {
    printf("Erro ao criar processo filho.\n");
    return 1;
  }

  // PROCESSO PAI
  else if (pid_filho > 0) {

    for (int i = 0; i < 1000; i++) {
      n += 1;
      printf("processo pai, pid=%d, n=%d\n", getpid(), n);
    }
    wait(NULL);
  }

  // PROCESSO FILHO
  else {
    pid_neto = fork();

    if (pid_neto < 0) {
      printf("Erro ao criar processo neto.\n");
      return 1;
    }

    // loop de 1000 vezes do processo filho
    else if (pid_neto > 0) {
      for (int i = 0; i < 1000; i++) {
        n += 10;
        printf("processo filho, pid=%d, n=%d\n", getpid(), n);
      }
      wait(NULL);
      exit(0);
    }

    // PROCESSO NETO
    else {
      // loop de 1000 vezes somando 100 à variável n
      for (int i = 0; i < 1000; i++) {
        n += 100;
        printf("processo neto, pid=%d, n=%d\n", getpid(), n);
      }

      exit(0);
    }
  }

  return 0;
}