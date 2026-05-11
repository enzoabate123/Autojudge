#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include "lab1.h"

void processo_neto(int n) {
    for (int i = 0; i < 1000; i++) {
        n += 100;
    }

    printf("processo neto, pid=%d, n=%d\n", getpid(), n);
}

void processo_filho(int n) {

    pid_t pid_neto = fork();

    if (pid_neto < 0) {
        printf("Erro ao criar neto\n");
        exit(1);
    }

    if (pid_neto == 0) {
        processo_neto(n);
        exit(0);
    }

    wait(NULL);

    for (int i = 0; i < 1000; i++) {
        n += 10;
    }

    printf("processo filho, pid=%d, n=%d\n", getpid(), n);
}

void processo_pai(int n) {

    pid_t pid_filho = fork();

    if (pid_filho < 0) {
        printf("Erro ao criar filho\n");
        exit(1);
    }

    if (pid_filho == 0) {
        processo_filho(n);
        exit(0);
    }

    wait(NULL);

    for (int i = 0; i < 1000; i++) {
        n += 1;
    }

    printf("processo pai, pid=%d, n=%d\n", getpid(), n);
}

int main() {

    int n = 1;

    processo_pai(n);

    return 0;
}