#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#define NUM_PROCESSOS 5
#define TAM_VETOR 10000

void multiplicaVetor(unsigned int *vet) {
  struct timeval inicio, fim;
  gettimeofday(&inicio, NULL);

  for (int i = 0; i < TAM_VETOR; i++) {
    vet[i] *= 2;
    vet[i] += 2;
  }

  gettimeofday(&fim, NULL);
  long segundos = fim.tv_sec - inicio.tv_sec;
  long microsegundos = fim.tv_usec - inicio.tv_usec;
  double tempo_gasto = segundos + microsegundos * 1e-6;
  printf("Tempo de execucao do processo %d: %f segundos\n", getpid(),
         tempo_gasto);
}

unsigned int *vetorPreenchido(int tam, int n) {
  unsigned int *vet = (unsigned int *)malloc(tam * sizeof(unsigned int));

  for (int i = 0; i < tam; i++) {
    vet[i] = n;
  }

  return vet;
}

int main() {
  unsigned int *vet = vetorPreenchido(TAM_VETOR, 5);
  pid_t pid;

  printf("Tamanho do vetor: %d\n", TAM_VETOR);

  for (int t = 0; t < NUM_PROCESSOS; t++) {
    pid = fork();

    if (pid < 0) {
      fprintf(stderr, "erro na criação do processo\n");
      return 1;
    } else if (pid == 0) {
      multiplicaVetor(vet);
      exit(0);
    }
  }

  for (int t = 0; t < NUM_PROCESSOS; t++) {
    wait(NULL);
  }

  int todos_iguais = 1;
  for (int n = vet[0], i = 1; i < TAM_VETOR; n = vet[i++]) {
    if (n != vet[i]) {
      printf("Valor diferente na posicao %d!\n", i);
      todos_iguais = 0;
    }
  }

  if (todos_iguais) {
    printf("Todas as posicoes sao iguais.\n");
  }

  printf("Valor do vetor na posicao 0 = %d\n", vet[0]);

  free(vet);

  return 0;
}
