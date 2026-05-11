#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid1, pid2, pid3;
    int i;

    pid1 = fork();

    if (pid1 < 0) {
        perror("Erro no fork do filho1");
        exit(1);
    }

    if (pid1 == 0) {
        for (i = 0; i < 1000; i++) {
            n = n + 1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    pid2 = fork();

    if (pid2 < 0) {
        perror("Erro no fork do filho2");
        exit(1);
    }

    if (pid2 == 0) {
        for (i = 0; i < 1000; i++) {
            n = n + 10;
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    pid3 = fork();

    if (pid3 < 0) {
        perror("Erro no fork do filho3");
        exit(1);
    }

    if (pid3 == 0) {
        for (i = 0; i < 1000; i++) {
            n = n + 100;
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("processo pai, pid=%d, todos os filhos terminaram\n", getpid());

    return 0;
}