//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab4_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#define _CRT_SECURE_NO_DEPRECATE
#define NUM_IRMAOS 10
#define TAM_VETOR 100000

#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main(void){

    int segmento, *n, id, pid, status_pai;

    segmento = shmget (IPC_PRIVATE, sizeof (int)*TAM_VETOR, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);

    n = (int *) shmat (segmento, 0, 0); 

    for(int i = 0; i < TAM_VETOR; i++) {
        n[i] = 1;
    }

    for (int i = 0; i < NUM_IRMAOS; i++){

        pid_t pid = fork();

        if (pid == 0){
            // Processo Filho
            for(int j = 0; j < TAM_VETOR; j++){
                n[j] *= 2;
                n[j] += 2;

                printf("Filho %d (PID %d): n[%d] = %d \n", i + 1, getpid(), j, n[j]);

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

    int ultimo = 0;
    int sucesso = 0;

    for (int i = 0; i<TAM_VETOR;i++){
        if (i==0){
            ultimo = n[i];
        }

        //printf("n[%d]: %d\n", i,n[i]);

        if (n[i]!=ultimo){
            printf("DIFERENTES em n[%d] (%d) e n[%d] (%d)\n", i-1, n[i-1],i,n[i]);
            sucesso = -1;
            break;
        }

    }

    if (sucesso == 0){
        printf("Iguais!\n");
    }

    shmdt (n);
    shmctl (segmento, IPC_RMID, 0);

    return 0;
}