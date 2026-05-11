#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

int main (int argc, char *argv[])
{
    signal(SIGFPE, SIG_IGN);
    int a = atoi(argv[1]);
    int b = atoi(argv[2]);
    int soma = a + b;
    int produto = a * b;
    int subtracao = a - b;
    int divisao = a / b;
    printf("Soma: %d\n", soma);
    printf("Produto: %d\n", produto);
    printf("Subtração: %d\n", subtracao);
    printf("Divisão: %d\n", divisao);
    return 0;
}