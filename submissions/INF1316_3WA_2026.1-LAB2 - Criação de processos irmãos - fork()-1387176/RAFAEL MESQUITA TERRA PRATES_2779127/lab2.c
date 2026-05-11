#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 1;
            printf("Contagem Filho1: n = %d\n", n);
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    pid2 = fork();
    if (pid2 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 10;
            printf("Contagem Filho2: n = %d\n", n);
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    pid3 = fork();
    if (pid3 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 100;
            printf("Contagem Filho3: n = %d\n", n);
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    printf("Processo pai: pid=%d - todos os filhos terminaram.\n", getpid());

    return 0;
}
