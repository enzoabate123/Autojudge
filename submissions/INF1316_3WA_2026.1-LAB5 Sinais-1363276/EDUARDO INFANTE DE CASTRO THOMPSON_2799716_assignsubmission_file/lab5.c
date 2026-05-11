#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void fpeHandler(int sig) {
    printf("Erro: divisao por zero detectada (SIGFPE)\n");
    exit(1);
}

int main() {
    signal(SIGFPE, fpeHandler);

    int a_int, b_int;
    float a_float, b_float;

    // Inteiros
    printf("Digite dois inteiros: ");
    scanf("%d %d", &a_int, &b_int);

    printf("Soma: %d\n", a_int + b_int);
    printf("Subtracao: %d\n", a_int - b_int);
    printf("Multiplicacao: %d\n", a_int * b_int);
    printf("Divisao: %d\n", a_int / b_int); // pode gerar SIGFPE

    // Reais
    printf("\nDigite dois numeros reais: ");
    scanf("%f %f", &a_float, &b_float);

    printf("Soma: %.2f\n", a_float + b_float);
    printf("Subtracao: %.2f\n", a_float - b_float);
    printf("Multiplicacao: %.2f\n", a_float * b_float);
    printf("Divisao: %.2f\n", a_float / b_float); // normalmente não gera SIGFPE

    return 0;
}