/* Exercício 3b - filhocidio com sleep(3) no filho */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define TIMEOUT 10

void childhandler(int signo);
int delay;

int main(int argc, char *argv[])
{
    pid_t pid;

    delay = TIMEOUT;

    signal(SIGCHLD, childhandler);

    if ((pid = fork()) < 0)
    {
        fprintf(stderr, "Erro ao criar filho\n");
        exit(-1);
    }

    if (pid == 0) /* child */
    {
        printf("[Filho %d] Indo dormir por 3 segundos...\n", getpid());
        sleep(3); /* filho dorme 3 segundos */
        printf("[Filho %d] Acordei e terminei!\n", getpid());
        exit(0);
    }
    else /* parent */
    {
        printf("[Pai %d] Esperando %d segundos...\n", getpid(), delay);
        sleep(delay);
        printf("Filho excedeu limite de %d segundos!\n", delay);
        kill(pid, SIGKILL);
    }

    return 0;
}

void childhandler(int signo)
{
    int status;
    pid_t pid = wait(&status);
    printf("Filho %d terminou dentro de %d segundos com estado %d.\n", pid, delay, status);
    exit(0);
}
