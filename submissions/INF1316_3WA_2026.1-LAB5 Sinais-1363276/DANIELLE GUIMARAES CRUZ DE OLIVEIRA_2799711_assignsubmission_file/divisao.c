#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


int main (int argc, char *argv[]){
    int num1, num2;
    void intHandle(int signal);
    printf("Entre com o primeiro numero: ");
    scanf("%d",&num1);
    printf("Entre com o segundo numero: ");
    scanf("%d",&num2);
   
    int soma,subtracao, divisao, multiplicacao;
   
    signal(SIGFPE, intHandle);
    soma = num1+num2;
    subtracao = num1 -num2;
    divisao = num1/num2;
    multiplicacao = num1*num2;
   
    printf("\n\nO resultado da soma é: %d\n", soma);
    printf("O resultado da subtracao é: %d\n", subtracao);
    printf("O resultado da divisao é: %d\n", divisao);
    printf("O resultado da multiplicacao é: %d\n", multiplicacao);
   
   return 0;
}

void intHandle(int signal){
    printf("sinal %d de erro por 0", signal);
    exit(0);
}
