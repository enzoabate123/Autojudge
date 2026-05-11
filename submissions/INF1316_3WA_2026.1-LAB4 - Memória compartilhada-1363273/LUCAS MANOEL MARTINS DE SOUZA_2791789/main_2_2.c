//Lucas Manoel Martins de Souza - 2320715 - 3WA

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <stdlib.h>

#define N_PROCESSOS 10
#define TAMANHO_VEC_10K 10000
#define TAMANHO_VEC_100K 100000

int main()
{
  // cria espaco compartihado, anexa mem_compartilhada nesse espaco compartilhado e inicia variavel compartilhada em 1
  int mem_compartilhada = shmget(IPC_PRIVATE, sizeof(int) * TAMANHO_VEC_100K, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
  int *p = (int *)shmat(mem_compartilhada, 0, 0);
  

  int iterador = 0;
	int status = 0; 

  for(int i = 0; i < TAMANHO_VEC_100K; i++) p[i] = 1;

  for(int i = 0; i < N_PROCESSOS; i++)
  {
    pid_t filho = fork();
    if(filho < 0)
    {
      perror("fork");
      exit(1);
    }
    if(filho == 0)
    {
      for(int j = 0; j < TAMANHO_VEC_100K; j++)
      {
        p[j] = (p[j] * 2) + 2;
      }
      exit(0);
    }
  }
  for(int i = 0; i < 10; i++)
  {
    wait(NULL);
  }

  int igual = 1;
  for (int i = 0; i < TAMANHO_VEC_100K; i++)
  {
    if(p[i] != p[0])
    {
      igual = 0;
      printf("Erro, valores diferentes encontrados no vetor: %d, %d\n", p[0], p[i]);
      break;
    }
  }

  if(igual) printf("Tudo igual: %d\n", p[0]);
  else printf("Valores diferentes encontrados no vetor\n");
  shmdt(p);
  shmctl(mem_compartilhada, IPC_RMID, 0);

	return 0;
}
