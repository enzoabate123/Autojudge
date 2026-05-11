//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab4_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#define _CRT_SECURE_NO_DEPRECATE
#define NUM_IRMAOS 3

#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main(void){

    int segmento, *n, id, pid, status_pai;

    segmento = shmget (IPC_PRIVATE, sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);

    n = (int *) shmat (segmento, 0, 0); 

    *n = 1;

    for (int i = 0; i < NUM_IRMAOS; i++){

        pid_t pid = fork();

        if (pid == 0){
            // Processo Filho
            int soma = 1;
            for(int k = 0; k < i; k++){
                soma *= 10;
            }

            for(int j = 0; j < 1000; j++){
                *n += soma;
                printf("Processo filho %d, pid=%d, n=%d\n", i+1, getpid(), *n);
            }

            //printf("Processo filho %d, pid=%d, n=%d\n", i+1, getpid(), n);
            exit(0);
        }
        else if (pid < 0){
            // Processo Pai
            exit(1);
        }
    }

    for(int i = 0; i < NUM_IRMAOS; i++){
        waitpid( -1, &status_pai, 0);
    }

    shmdt (n);
    shmctl (segmento, IPC_RMID, 0);

    return 0;
}