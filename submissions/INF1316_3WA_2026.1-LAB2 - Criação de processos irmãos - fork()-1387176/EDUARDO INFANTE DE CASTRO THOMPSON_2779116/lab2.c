/*stdio.h, unistd.h, sys/wait.h, stdlib.h*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void)
{
    int n = 1;
    pid_t pai, filho1, filho2, filho3;
    filho1 = fork();
    if (filho1 == 0) { //se for o pai
        for (int i = 0; i < 1000; i++) {
            n++;
        }
        printf("Processo filho1: pid = %d, n = %d\n", getppid(), n);
        return 0;
    }
    filho2 = fork();
    if (filho2 == 0) { //se for o pai
        for (int i = 0; i < 1000; i++) {
            n += 10;
        }
        printf("Processo filho2: pid = %d, n = %d\n", getppid(), n);
        return 0;
    }
    filho3 = fork();
    if (filho3 == 0) { //se for o pai
        for (int i = 0; i < 1000; i++) {
            n += 100;
        }
        printf("Processo filho3: pid = %d, n = %d\n", getppid(), n);
        return 0;
    }
    wait(NULL);
    wait(NULL);
    wait(NULL);
    return 0;
}