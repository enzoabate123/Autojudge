#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]){

    //Criar uma memória compartilhada para o vetor
    int size = 10000;
    int shmid = shmget(IPC_PRIVATE, size * sizeof(int), IPC_CREAT | 0666);
    int *vetor = (int *)shmat(shmid, NULL, 0);

    //Defina todos os valores do vetor como 1.
    for(int i=0; i<size; i++){
        vetor[i] = 1;
    }

    //criar os processos irmãos

    for(int i=0; i< 10; i++){
        pid_t pid = fork();

        //verificação de erro
        if(pid < 0){
            perror("fork failed");
            exit(1);
        }
        if(pid == 0){
            //processo filho
            int start = i * 1000; 
            int end = start + 1000; 
            for(int j= start; j<end; j++){
                vetor[i] = vetor[i] * 2 + 2; 
            }

            exit(0);
        }
    }

    //O pai espera pelo filho
    for(int i =0; i< size; i++){
        wait(NULL);
    }

    //verificação
    int expected = vetor[0];
    int valid = 1; 

    for(int i=1; i<size; i++){
        if(vetor[i] != expected){
            valid = 0; 
            break; 
        }
    }

    if(valid){
        printf("Os valores são iguais.: %d\n", expected);
    }
    else{
        printf("Os valores não são iguais.");
    }


    //cleanup
    shmdt(vetor);
    shmctl(shmid, IPC_RMID, NULL);

    return 0; 
}