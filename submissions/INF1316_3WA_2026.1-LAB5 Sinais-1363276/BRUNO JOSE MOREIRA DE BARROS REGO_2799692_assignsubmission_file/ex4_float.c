/* Exercício 4 - Operacoes com numeros reais (float) */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <setjmp.h>

static jmp_buf jump_buffer;

void fpeHandler(int sinal);

int main(void)
{
    float a, b;

    signal(SIGFPE, fpeHandler);

    printf("=== Operacoes com numeros reais (float) ===\n");
    printf("Digite dois numeros reais: ");
    scanf("%f %f", &a, &b);

    printf("\nResultados:\n");
    printf("%.2f + %.2f = %.2f\n", a, b, a + b);
    printf("%.2f - %.2f = %.2f\n", a, b, a - b);
    printf("%.2f * %.2f = %.2f\n", a, b, a * b);

    /* Para float, divisao por zero nao gera SIGFPE - gera inf ou nan */
    if (b == 0.0)
        printf("%.2f / %.2f = AVISO: Divisao por zero! (resultado: %f)\n", a, b, a / b);
    else
        printf("%.2f / %.2f = %.2f\n", a, b, a / b);

    return 0;
}

void fpeHandler(int sinal)
{
    printf("\n*** SIGFPE recebido (sinal %d): Erro de ponto flutuante! ***\n", sinal);
    exit(1);
}
