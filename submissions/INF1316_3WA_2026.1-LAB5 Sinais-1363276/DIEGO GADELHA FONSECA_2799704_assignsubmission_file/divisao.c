#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

void fpe_handler(int s) {
    printf("Erro: Operacao aritmetica invalida detectada!\n");
    exit(1); // Se nao sair, entra em loop infinito
}

int main() {
    int a, b;
    printf("Digite dois inteiros: ");
    scanf("%d %d", &a, &b);
    printf("Resultado a+b: %d\n", a + b);
    printf("Resultado a-b: %d\n", a - b);
    printf("Resultado a/b: %d\n", a / b);
    printf("Resultado a*b: %d\n", a * b);
    return 0;
}