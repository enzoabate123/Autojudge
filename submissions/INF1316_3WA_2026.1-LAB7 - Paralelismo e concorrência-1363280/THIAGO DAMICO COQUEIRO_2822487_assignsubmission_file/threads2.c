#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define NUM_THREADS 5
#define TAM_VETOR 10000

void *multiplicaVetor(void *vetor) {
  unsigned int *vet = (unsigned int *)vetor;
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

  printf("Tempo de execucao da thread %lu: %f segundos\n",
         (unsigned long)pthread_self(), tempo_gasto);

  pthread_exit(NULL);
}

unsigned int *vetorPreenchido(int tam, int n) {
  unsigned int *vet = (unsigned int *)malloc(tam * sizeof(unsigned int));
  for (int i = 0; i < tam; i++) {
    vet[i] = n;
  }
  return vet;
}

int main() {

  printf("Tamanho do vetor: %d\n", TAM_VETOR);

  unsigned int *vet = vetorPreenchido(TAM_VETOR, 5);
  pthread_t threads[NUM_THREADS];
  for (int t = 0; t < NUM_THREADS; t++) {
    int status_criacao =
        pthread_create(&threads[t], NULL, multiplicaVetor, (void *)vet);
    if (status_criacao != 0) {
      fprintf(stderr, "Erro ao criar a thread %d\n", t);
      return 1;
    }
  }

  for (int t = 0; t < NUM_THREADS; t++) {
    pthread_join(threads[t], NULL);
  }

  unsigned int n = 5; // valor esperado!
  for (int i = 0; i < NUM_THREADS; i++) {
    n *= 2;
    n += 2;
  }

  int todos_iguais = 1;
  for (int i = 0; i < TAM_VETOR; i++) {
    if (n != vet[i]) {
      printf("Valor diferente na posicao %d!\n", i);
      todos_iguais = 0;
    }
  }

  if (todos_iguais) {
    printf("Todas as posicoes sao iguais.\n");
  }
  printf("Valor final do vetor na posicao 0 = %u\n", vet[0]);

  free(vet);
  return 0;
}
