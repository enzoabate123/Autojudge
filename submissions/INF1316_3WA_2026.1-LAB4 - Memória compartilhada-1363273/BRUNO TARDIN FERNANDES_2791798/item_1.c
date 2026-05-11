#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/mman.h>

int main() {
    int *n = mmap(NULL, sizeof(int),
                  PROT_READ | PROT_WRITE,
                  MAP_SHARED | MAP_ANONYMOUS,
                  -1, 0);

    if (n == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    *n = 1;

    pid_t pid1, pid2, pid3;

    pid1 = fork();

    if (pid1 < 0) {
        perror("fork");
        munmap(n, sizeof(int));
        exit(1);
    }

    if (pid1 == 0) {
        for (int i = 0; i < 1000; i++)
            *n = *n + 1;

        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);

        munmap(n, sizeof(int));
        exit(0);
    }

    pid2 = fork();

    if (pid2 < 0) {
        perror("fork");
        munmap(n, sizeof(int));
        exit(1);
    }

    if (pid2 == 0) {
        for (int i = 0; i < 1000; i++)
            *n = *n + 10;

        printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);

        munmap(n, sizeof(int));
        exit(0);
    }

    pid3 = fork();

    if (pid3 < 0) {
        perror("fork");
        munmap(n, sizeof(int));
        exit(1);
    }

    if (pid3 == 0) {
        for (int i = 0; i < 1000; i++)
            *n = *n + 100;

        printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);

        munmap(n, sizeof(int));
        exit(0);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    printf("Processo pai, pid=%d, todos os filhos terminaram. n=%d\n", getpid(), *n);
    printf("Valor esperado sem concorrencia/race condition: 111001\n");

    munmap(n, sizeof(int));

    return 0;
}