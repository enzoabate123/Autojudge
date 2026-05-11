#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void tratador_sigfpe(int signal) {
    printf("Recebido SIGFPE (Sinal %d)!\n", signal);
    printf("O processador detectou uma operação matemática ilegal (divisão inteira por zero).\n");
    exit(-1);
}

int main() {
    signal(SIGFPE, tratador_sigfpe);
    float f1, f2;
    printf("--- (FLOAT) ---\n");
    printf("Digite dois números reais (separados por espaço): ");
    scanf("%f %f", &f1, &f2);

    printf("Soma: %f\n", f1 + f2);
    printf("Subtração: %f\n", f1 - f2);
    printf("Multiplicação: %f\n", f1 * f2);
    printf("Divisão: %f\n\n", f1 / f2); 

    int i1, i2;
    printf("--- (INT) ---\n");
    printf("Digite dois números inteiros (separados por espaço): ");
    scanf("%d %d", &i1, &i2);

    printf("Soma: %d\n", i1 + i2);
    printf("Subtração: %d\n", i1 - i2);
    printf("Multiplicação: %d\n", i1 * i2);
    printf("Divisão: %d\n", i1 / i2);

    return 0;
}