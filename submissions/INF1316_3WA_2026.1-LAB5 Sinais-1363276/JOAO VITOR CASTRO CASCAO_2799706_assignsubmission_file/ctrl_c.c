/*
 * Intercepta SIGINT (Ctrl-C) e SIGQUIT (Ctrl-\)
 * Teste COM e SEM os comandos signal()
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#define EVER ;;

void intHandler(int sinal);
void quitHandler(int sinal);

int main(void) {
    void (*p)(int);

     puts("SEM handlers. Ctrl-C encerra normalmente.");


    for(EVER);

    return 0;
}

void intHandler(int sinal) {
    printf("Voce pressionou Ctrl-C (sinal %d) - processo nao encerrado!\n", sinal);
    signal(SIGINT, intHandler);
}

void quitHandler(int sinal) {
    printf("Voce pressionou Ctrl-\\ (sinal %d) - encerrando...\n", sinal);
    exit(0);
}

