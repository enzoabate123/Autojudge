#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int n = 1;
    pid_t filho1, filho2, filho3;

    filho1 = fork();

    if (filho1 == 0) {
        for (int i = 0; i < 1000; i++) {
            n = n + 1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    filho2 = fork();

    if (filho2 == 0) {
        for (int i = 0; i < 1000; i++) {
            n = n + 10;
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    filho3 = fork();

    if (filho3 == 0) {
        for (int i = 0; i < 1000; i++) {
            n = n + 100;
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    printf("processo pai, pid=%d, aguardando filhos...\n", getpid());

    waitpid(filho1, NULL, 0);
    waitpid(filho2, NULL, 0);
    waitpid(filho3, NULL, 0);

    printf("processo pai, pid=%d, todos os filhos terminaram.\n", getpid());

    return 0;
}