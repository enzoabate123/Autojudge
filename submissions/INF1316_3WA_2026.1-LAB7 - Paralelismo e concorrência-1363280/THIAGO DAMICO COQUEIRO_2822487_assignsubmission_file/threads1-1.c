#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>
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

void vetorPreenchido(unsigned int *vet, int tam, int n) {
  for (int i = 0; i < tam; i++) {
    vet[i] = n;
  }
}

int main() {
  printf("Tamanho do vetor: %d\n", TAM_VETOR);

  pid_t pid;

  int shmid = shmget(IPC_PRIVATE, TAM_VETOR * sizeof(int),
                     IPC_CREAT | S_IRUSR | S_IWUSR);
  if (shmid < 0) {
    perror("Erro no shmget");
    exit(1);
  }

  unsigned int *vet = (unsigned int *)shmat(shmid, NULL, 0);
  vetorPreenchido(vet, TAM_VETOR, 5);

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

  unsigned int n = 5; // valor esperado!
  for (int i = 0; i < NUM_PROCESSOS; i++) {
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

  printf("Valor do vetor na posicao 0 = %u\n", vet[0]);

  // free(vet);
  shmdt(vet);
  shmctl(shmid, IPC_RMID, 0);

  return 0;
}
