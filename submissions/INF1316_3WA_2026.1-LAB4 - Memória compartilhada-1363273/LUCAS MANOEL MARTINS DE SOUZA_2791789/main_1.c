//Lucas Manoel Martins de Souza - 2320715 - 3WA

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <stdlib.h>

int main()
{
  // cria espaco compartihado, anexa *p nesse espaco compartilhado e inicia variavel compartilhada em 1
  int mem_compartilhada = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
  int *p = (int *)shmat(mem_compartilhada, 0, 0);
  *p = 1;

  int pid;
	int status = 0;

  // 1) Refaça o LAB2 colocando a variável n na memória compartilhada. Responda as perguntas feitas naquele lab.
  int filho1 = fork();
  if(filho1 != 0)
	{
		for(int i = 0; i < 1000; i++) *p+=1;
		printf("processo filho 1, pid = %d, p = %d\n", getpid(), *p);
		exit(1);
	}
	waitpid(filho1, &status, 0);
	
	pid_t filho2 = fork();
	if(filho2 != 0)
	{
		for(int i = 0; i < 1000; i++) *p+=10;
		printf("processo filho 2, pid = %d, p = %d\n", getpid(), *p);
		exit(1);
	}
	waitpid(filho2, &status, 0);

	pid_t filho3 = fork();
	if(filho3 != 0)
	{
		for(int i = 0; i < 1000; i++) *p+=100;
		printf("processo filho 3, pid = %d, p = %d\n", getpid(), *p);
		exit(1);
	}
	waitpid(filho3, &status, 0);

  shmdt(p);
  shmctl(mem_compartilhada, IPC_RMID, 0);

	return 0;
}
