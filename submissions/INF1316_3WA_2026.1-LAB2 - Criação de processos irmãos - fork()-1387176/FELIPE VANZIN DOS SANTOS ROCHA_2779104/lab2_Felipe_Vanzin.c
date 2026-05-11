#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() 
{
    int n = 1;
    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1 < 0) {
        perror("Erro no fork 1");
        exit(1);
    } 
    else if (pid1 == 0)                            //FILHO 1
    {
        for (int i = 0; i < 1000; i++) {
            n += 1;
            printf("F1: %d\n", n);
        }
        printf("Processo Filho 1, pid=%d, n=%d\n", getpid(), n);
        exit(0); 
    }

    pid2 = fork();
    if (pid2 < 0) 
    {
        perror("Erro no fork 2");
        exit(1);
    } 
    else if (pid2 == 0)                             //FILHO 2
    {
        for (int i = 0; i < 1000; i++) {
            n += 10;
            printf("F2: %d\n", n);
        }
        printf("Processo Filho 2, pid=%d, n=%d\n", getpid(), n);
        exit(0); 
    }

    pid3 = fork();
    if (pid3 < 0) 
    {
        perror("Erro no fork 3");
        exit(1);
    } 
    else if (pid3 == 0)                                //FILHO 3
    {
        for (int i = 0; i < 1000; i++) {
            n += 100;
            printf("F3: %d\n", n);
        }
        printf("Processo Filho 3, pid=%d, n=%d\n", getpid(), n);
        exit(0); 
    }

    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("Processo pai, pid=%d.\n", getpid());

    return 0;
}