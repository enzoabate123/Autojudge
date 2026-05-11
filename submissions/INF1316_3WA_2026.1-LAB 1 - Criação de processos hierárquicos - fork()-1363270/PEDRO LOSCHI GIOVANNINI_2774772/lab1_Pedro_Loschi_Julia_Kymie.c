#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid_filho, pid_neto;

    pid_filho = fork();

    if (pid_filho < 0) {
        printf("Erro ao criar filho.\n");
        exit(1);
    }

    if (pid_filho > 0) {
        //pai
        for (int i = 0; i < 1000; i++) {
            n = n + 1;
            printf("processo pai, pid=%d, n=%d\n", getpid(), n);
        }

        waitpid(pid_filho, NULL, 0);   //espera filho
    }
    else {
        //filho
        pid_neto = fork();

        if (pid_neto < 0) {
            printf("Erro ao criar neto.\n");
            exit(1);
        }

        if (pid_neto > 0) {
            for (int i = 0; i < 1000; i++) {
                n = n + 10;
                printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            }
            waitpid(pid_neto, NULL, 0);   //espera neto
        }
        else {
            //neto
            for (int i = 0; i < 1000; i++) {
                n = n + 100;
                printf("processo neto, pid=%d, n=%d\n", getpid(), n);
            }
            exit(0);
        }
        exit(0);
    }
    return 0;
}