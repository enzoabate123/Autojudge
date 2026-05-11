//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab1_Saulo_Canto_3WA

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#define _CRT_SECURE_NO_DEPRECATE

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
    int n = 1;

    int status_pai;
    int status_filho;

    if (fork()!=0){
        //codigo pai n += 1
        int pid_pai = getpid();

        for(int i =0; i<1000;i++){
            n += 1;
            printf("processo pai, pid=%d, n=%d\n",pid_pai,n);
        }

        waitpid( -1, &status_pai, 0); 

        //printf("processo pai, pid=%d, n=%d\n",pid_pai,n);

    }
    else{
        if (fork()!=0){
            //codigo filho n += 10
            int pid_filho = getpid();

            for(int i =0; i<1000;i++){
                n += 10;
                printf("processo filho, pid=%d, n=%d\n",pid_filho,n);
            }

            waitpid(-1, &status_filho, 0);

            //printf("processo filho, pid=%d, n=%d\n",pid_filho,n);

        } 
        else{
            //codigo neto n += 100;
            int pid_neto = getpid();

            for(int i =0; i<1000;i++){
                n += 100;
                printf("processo neto, pid=%d, n=%d\n",pid_neto,n);
            }

            //printf("processo neto, pid=%d, n=%d\n",pid_neto,n);
        
        }
    }

    return 0;
}