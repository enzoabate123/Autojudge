#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
    pid_t filho1, filho2;
    int i;

    filho1 = fork();

    if (filho1 < 0)
    {
        perror("fork filho1");
        return 1;
    }

    if (filho1 == 0)
    {
        while (1)
        {
            printf("Filho 1 executando - pid=%d\n", getpid());
            fflush(stdout);
            sleep(1);
        }
    }

    filho2 = fork();

    if (filho2 < 0)
    {
        perror("fork filho2");
        return 1;
    }

    if (filho2 == 0)
    {
        while (1)
        {
            printf("Filho 2 executando - pid=%d\n", getpid());
            fflush(stdout);
            sleep(1);
        }
    }

    kill(filho1, SIGSTOP);
    kill(filho2, SIGSTOP);

    printf("Pai escalonador: filho1=%d, filho2=%d\n", filho1, filho2);

    for (i = 0; i < 15; i++)
    {
        if (i % 2 == 0)
        {
            printf("Pai: executando filho 1\n");
            kill(filho1, SIGCONT);
            sleep(1);
            kill(filho1, SIGSTOP);
        }
        else
        {
            printf("Pai: executando filho 2\n");
            kill(filho2, SIGCONT);
            sleep(1);
            kill(filho2, SIGSTOP);
        }
    }

    printf("Pai: encerrando os filhos\n");
    kill(filho1, SIGKILL);
    kill(filho2, SIGKILL);

    wait(NULL);
    wait(NULL);

    printf("Pai: terminou\n");

    return 0;
}