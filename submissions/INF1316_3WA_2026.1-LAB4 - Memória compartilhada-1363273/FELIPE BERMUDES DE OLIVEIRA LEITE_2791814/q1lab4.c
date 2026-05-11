//Felipe Bermudes
//2421786

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main() {
    // 1. cria o segmento de memória compartilhada 
    int segmento = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    
    // 2. associa attach a memória ao processo pai
    int *n = (int*) shmat(segmento, 0, 0);
    *n = 1; // Valor inicial

    // criação dos 3 processos irmãos
    for(int i = 0; i < 3; i++) {
        if(fork() == 0) {
            // codigo de cada filho
            if(i == 0) {
                for(int j = 0; j < 1000; j++) *n += 1;
                printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
            } 
            else if(i == 1) {
                for(int j = 0; j < 1000; j++) *n += 10;
                printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
            } 
            else if(i == 2) {
                for(int j = 0; j < 1000; j++) *n += 100;
                printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
            }
            
            shmdt(n); // desconecta o filho
            exit(0);  
        }
    }

    // pai espera todos os filhos
    for(int i = 0; i < 3; i++) {
        wait(NULL);
    }

    printf("Processo pai encerrando. Valor final na memoria: %d\n", *n);

    // pai destroi a memória compartilhada
    shmctl(segmento, IPC_RMID, 0);
    return 0;
}