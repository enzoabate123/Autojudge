/* Exercício 1 - ctrl-c.c SEM handlers (signal removido) */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

#define EVER ;;

void intHandler(int sinal);
void quitHandler(int sinal);

int main(void)
{
    /* signal() removidos - comportamento default dos sinais */
    /* signal(SIGINT, intHandler);  -- REMOVIDO */
    /* signal(SIGQUIT, quitHandler); -- REMOVIDO */

    puts("Programa sem handlers. Ctrl-C e Ctrl-\\ usam acao default.");

    for (EVER);

    return 0;
}

void intHandler(int sinal)
{
    printf("\nVoce pressionou Ctrl-C (sinal %d)\n", sinal);
}

void quitHandler(int sinal)
{
    printf("\nTerminando o processo... (sinal %d)\n", sinal);
    exit(0);
}
