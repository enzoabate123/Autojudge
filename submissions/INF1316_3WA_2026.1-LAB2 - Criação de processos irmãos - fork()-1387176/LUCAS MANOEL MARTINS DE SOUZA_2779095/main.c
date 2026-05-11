#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
	int n = 1;
	int status = 0;

	pid_t filho1 = fork();

	if(filho1 != 0)
	{
		for(int i = 0; i < 1000; i++) n++;
		printf("processo filho 1, pid = %d, n = %d\n", getpid(), n);
		exit(1);
	}
	waitpid(filho1, &status, 0);
	
	pid_t filho2 = fork();
	if(filho2 != 0)
	{
		for(int i = 0; i < 1000; i++) n+=10;
		printf("processo filho 2, pid = %d, n = %d\n", getpid(), n);
		exit(1);
	}
	waitpid(filho2, &status, 0);

	pid_t filho3 = fork();
	if(filho3 != 0)
	{
		for(int i = 0; i < 1000; i++) n+=100;
		printf("processo filho 3, pid = %d, n = %d\n", getpid(), n);
		exit(1);
	}	
	waitpid(filho3, &status, 0);

	return 0;
}
