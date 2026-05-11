#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int n = 1;
    pid_t pid_filho, pid_neto;

    pid_filho = fork();

    if (pid_filho < 0) {
        perror("Erro no fork do filho");
        exit(1);
    }

    if (pid_filho == 0) {
        /* Processo filho */
        pid_neto = fork();

        if (pid_neto < 0) {
            perror("Erro no fork do neto");
            exit(1);
        }

        if (pid_neto == 0) {
            /* Processo neto */
            for (int i = 0; i < 1000; i++) {
                n += 100;
                printf("processo neto, pid=%d, n=%d\n", getpid(), n);
            }

            exit(0);
        } else {
            /* Processo filho */
            for (int i = 0; i < 1000; i++) {
                n += 10;
                printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            }

            wait(NULL); /* espera o neto terminar */
            exit(0);
        }
    } else {
        /* Processo pai */
        for (int i = 0; i < 1000; i++) {
            n += 1;
            printf("processo pai, pid=%d, n=%d\n", getpid(), n);
        }

        wait(NULL); /* espera o filho terminar */
    }

    return 0;
}