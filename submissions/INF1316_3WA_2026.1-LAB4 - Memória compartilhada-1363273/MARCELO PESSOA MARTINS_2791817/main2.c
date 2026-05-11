#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <sys/ipc.h>

#define V_SIZE 1000000

int main (void) {
    int segmento = shmget (IPC_PRIVATE, V_SIZE * sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int * vetor = (int *) shmat (segmento, 0, 0);
    for(int i = 0; i<V_SIZE;i++) {
        vetor[i] = 1;
    }
    for(int i = 0; i<10;i++) {
        pid_t pid = fork();
        if(pid == 0) {
            for(int i = 0; i < V_SIZE; i++) {
                vetor[i] = 2*vetor[i] + 2;
            }
            shmdt(vetor);
            exit(1);
        }
        else if (pid > 0) {
            continue;
        }
        else {
            perror("Erro: falha no fork");
            exit(1);
        }
    }
    while(wait(NULL) != -1);
    int igual = 1;
    for(int i = 0; i < V_SIZE; i++) {
        //printf("%d: %d\n", i+1, vetor[i]);
        if((i+1) < V_SIZE) {
            if(vetor[i] != vetor[i+1]) {
                igual--;
                break; 
            }
        }
    }
    printf("Os valores sao %s!\n", igual ? "iguais":"diferentes");
    shmdt(vetor);
    shmctl(segmento, IPC_RMID, NULL);
    return 0;
}