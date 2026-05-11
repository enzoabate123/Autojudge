#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void trata_fpe(int sinal) {
    printf("\nSinal SIGFPE (%d) capturado: Excecao de Ponto Flutuante (divisao por zero de inteiros).\n", sinal);
    exit(1);
}

int main() {
    signal(SIGFPE, trata_fpe);

    float r1, r2;
    printf("--- Reais ---\nNumeros: ");
    scanf("%f %f", &r1, &r2);
    printf("Soma: %.2f | Sub: %.2f | Mult: %.2f | Div: %.2f\n", r1+r2, r1-r2, r1*r2, r1/r2);

    int i1, i2;
    printf("\n--- Inteiros ---\nNumeros: ");
    scanf("%d %d", &i1, &i2);
    printf("Soma: %d | Sub: %d | Mult: %d\n", i1+i2, i1-i2, i1*i2);
    printf("Div: %d\n", i1/i2); // Gera SIGFPE se i2 = 0

    return 0;
}