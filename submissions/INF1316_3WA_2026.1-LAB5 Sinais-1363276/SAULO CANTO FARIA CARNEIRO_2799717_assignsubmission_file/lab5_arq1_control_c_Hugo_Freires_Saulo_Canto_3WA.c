#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static void tratar_sigint(int sinal) {
    printf("\nVoce pressionou Ctrl-C (sinal %d), mas o processo continuara executando.\n", sinal);
    fflush(stdout);
}

static void tratar_sigquit(int sinal) {
    printf("\nVoce pressionou Ctrl-\\ (sinal %d). Encerrando o processo com seguranca.\n", sinal);
    fflush(stdout);
    exit(0);
}

int main(void) {
    printf("PID: %d\n", getpid());
    puts("Ctrl-C foi interceptado. Use Ctrl-\\ para terminar.\n");
    fflush(stdout);

    signal(SIGINT, tratar_sigint);
    signal(SIGQUIT, tratar_sigquit);

    while (1) {
        pause();
    }

    return 0;
}
