#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define TAM 10
#define QTD 10

int main(void) {
  printf("Teste com tamanho %d\n", 1000 * TAM);

  int status;

  int shmid = shmget(IPC_PRIVATE, TAM * 1000 * sizeof(int),
                     IPC_CREAT | S_IRUSR | S_IWUSR);
  if (shmid < 0) {
    perror("Erro no shmget");
    exit(1);
  }

  int *vetor = (int *)shmat(shmid, NULL, 0);
  for (int i = 0; i < TAM * 1000; i++) {
    vetor[i] = 1;
  }

  for (int i = 0; i < QTD; i++) {
    pid_t filhoX = fork();

    if (filhoX == 0) {
      for (int j = 0; j < TAM * 1000; j++) {
        vetor[j] *= 2;
        vetor[j] += 2;
      }
      printf("Processo filho%d: pid = %d\n", i + 1, getpid());
      exit(0);
    }
  }

  for (int i = 0; i < QTD; i++) {
    wait(&status);
  }

  int n = 1; // valor esperado
  for (int i = 0; i < TAM; i++) {
    n *= 2;
    n += 2;
  }

  printf("Teste dos valores\n");
  int sucesso = 1;
  int qtd_falhas = 0;
  for (int i = 1; i < TAM * 1000; i++) {
    if (vetor[i] != n) {
      qtd_falhas++;
      sucesso = 0;
    }
  }
  if (sucesso) {
    printf("sucesso! :)\n");
  } else {
    printf("Quantidade de falhas: %d\n", qtd_falhas);
  }

  shmdt(vetor);
  shmctl(shmid, IPC_RMID, 0);

  return 0;
}
