/* Exercício 1 - ctrl-c.c com handlers */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

#define EVER ;;

void intHandler(int sinal);
void quitHandler(int sinal);

int main(void)
{
    void (*p)(int);

    p = signal(SIGINT, intHandler);
    printf("Endereco do manipulador anterior de SIGINT: %p\n", p);

    p = signal(SIGQUIT, quitHandler);
    printf("Endereco do manipulador anterior de SIGQUIT: %p\n", p);

    puts("Ctrl-C desabilitado. Use Ctrl-\\ para terminar");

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
