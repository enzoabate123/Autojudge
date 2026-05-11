/*
 * Exercício 2 - interceptar SIGKILL
 * Tenta registrar um handler para o sinal SIGKILL (sinal 9)
 *
 * Compile: gcc -o ex2_sigkill ex2_sigkill.c
 * Execute: ./ex2_sigkill
 * Em outro terminal: kill -9 <PID>
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

#define EVER ;;

void killHandler(int sinal) {
    /* Esta função NUNCA será chamada para SIGKILL */
    printf("Handler SIGKILL chamado (sinal %d)\n", sinal);
    exit(0);
}

int main(void) {
    void (*ret)(int);

    printf("PID deste processo: %d\n", getpid());
    printf("Tentando interceptar SIGKILL (sinal %d)...\n", SIGKILL);

    ret = signal(SIGKILL, killHandler);

    if (ret == SIG_ERR) {
        perror("Erro: nao foi possivel interceptar SIGKILL");
        printf("\nConclusao: SIGKILL NAO pode ser interceptado, bloqueado\n");
        printf("ou ignorado. O kernel sempre mata o processo.\n");
        exit(1);
    }

    /* Se chegou aqui (nao deveria em Linux), entra em loop */
    printf("Handler registrado (improvavel). Rodando em loop...\n");
    printf("Envie: kill -9 %d\n", getpid());

    for(EVER) {
        sleep(1);
        printf("Ainda vivo...\n");
    }

    return 0;
}
