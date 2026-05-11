/* Exercício 4 - Operacoes com numeros inteiros */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void fpeHandler(int sinal);

int main(void)
{
    int a, b;

    signal(SIGFPE, fpeHandler);

    printf("=== Operacoes com numeros inteiros ===\n");
    printf("Digite dois numeros inteiros: ");
    scanf("%d %d", &a, &b);

    printf("\nResultados:\n");
    printf("%d + %d = %d\n", a, b, a + b);
    printf("%d - %d = %d\n", a, b, a - b);
    printf("%d * %d = %d\n", a, b, a * b);

    /* Para inteiros, divisao por zero GERA SIGFPE */
    printf("%d / %d = %d\n", a, b, a / b);

    return 0;
}

void fpeHandler(int sinal)
{
    printf("\n*** SIGFPE recebido (sinal %d): Divisao inteira por zero! ***\n", sinal);
    printf("Operacao de divisao abortada.\n");
    exit(1);
}
