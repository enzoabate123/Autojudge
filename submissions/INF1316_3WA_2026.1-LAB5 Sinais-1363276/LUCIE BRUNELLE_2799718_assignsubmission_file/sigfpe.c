#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <fenv.h>

void handle_sigfpe(int sig);

int main(){

    int val1, val2;
    signal(SIGFPE, handle_sigfpe);

    //float val1, val2; 

    printf("Insira dois números reais para realizar operações básicas com\n");
    //leia a entrada do usuário
    scanf("%d %d", &val1, &val2);

    printf("Adição: %d \n", val1+val2);
    printf("Subtração: %d \n", val1-val2);
    printf("Multiplicação: %d \n", val1*val2);
    printf("Divisão: %d \n", val1/val2);

    /*if(val2 == 0){
       printf("Erro: O valor não pode ser 0.\n");
    }else{
         printf("Divisão: %d \n", val1/val2);
    }*/

    return 0; 
}

void handle_sigfpe(int sig) {
    printf("Erro: Detecção de divisão por zero (SIGFPE)\n");
    exit(1);
}