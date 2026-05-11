//Diana Ibanez-Sosa
//Matricula: 2611525

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <fenv.h>


void handle_sigfpe(int sig) {
    printf("Erro: Detecção de divisão por zero (SIGFPE)\n");
    exit(1);
}

int main(){

    signal(SIGFPE, handle_sigfpe);

    float val1, val2; 
    float add, sub, div, mult; 

    printf("Por favor, insira dois números reais para realizar operações básicas com\n");
    //leia a entrada do usuário
    scanf("%f %f", &val1, &val2);

    printf("Resultados: \n");
    printf("-------------------------------------------\n");
    printf("Adição: %f \n", val1+val2);
    printf("Subtração: %f \n", val1-val2);
    printf("Multiplicação: %f \n", val1*val2);
    
    // if(val2 == 0){
    //     printf("Erro: O valor não pode ser 0.");
    // }else{
    //     printf("Divisão: %f \n", val1/val2);
    // }

    printf("Divisão: %f \n", val1/val2);


    return 0; 
}