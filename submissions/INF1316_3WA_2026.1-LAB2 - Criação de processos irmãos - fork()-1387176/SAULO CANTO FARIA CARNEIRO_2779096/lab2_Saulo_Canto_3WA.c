//lab2_Saulo_Canto_3WA

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#define _CRT_SECURE_NO_DEPRECATE
#define NUM_IRMAOS 3

#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void){

    int n = 1;

    int status_pai;

    for (int i = 0; i < NUM_IRMAOS; i++){

        pid_t pid = fork();

        if (pid == 0){

            int soma = 1;
            for(int k = 0; k < i; k++){
                soma *= 10;
            }

            for(int j = 0; j < 1000; j++){
                n += soma;
                printf("Processo filho %d, pid=%d, n=%d\n", i+1, getpid(), n);
            }

            //printf("Processo filho %d, pid=%d, n=%d\n", i+1, getpid(), n);
            exit(0);
        }
        else if (pid < 0){
            exit(1);
        }
    }

    for(int i = 0; i < NUM_IRMAOS; i++){
        waitpid( -1, &status_pai, 0);
    }

    return 0;
}