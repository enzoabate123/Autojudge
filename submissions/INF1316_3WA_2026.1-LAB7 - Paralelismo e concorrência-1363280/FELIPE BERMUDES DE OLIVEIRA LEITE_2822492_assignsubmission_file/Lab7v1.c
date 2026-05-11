#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/time.h>

#define TAMANHO 10000
#define TRABALHADORES 10

int main() {
    int segmento = shmget(IPC_PRIVATE, TAMANHO * sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int *vetor = (int*) shmat(segmento, 0, 0);

    for(int i = 0; i < TAMANHO; i++) {
        vetor[i] = 5;
    }
    
    for(int w = 0; w < TRABALHADORES; w++) {
        if(fork() == 0) {
            struct timeval inicio, fim;
            gettimeofday(&inicio, NULL);

            for(int i = 0; i < TAMANHO; i++) {
                vetor[i] = (vetor[i] * 2) + 2;
            }

            gettimeofday(&fim, NULL);
            double tempo_execucao = (fim.tv_sec - inicio.tv_sec) + (fim.tv_usec - inicio.tv_usec) / 1000000.0;
            printf("PID %d executou em: %f segundos\n", getpid(), tempo_execucao);
            
            shmdt(vetor);
            exit(0);
        }
    }

    for(int i = 0; i < TRABALHADORES; i++) {
        wait(NULL);
    }
    
    int iguais = 1;
    int ref = vetor[0];
    for(int i = 1; i < TAMANHO; i++) {
        if(vetor[i] != ref) { 
            iguais = 0; break; 
        }
    }

    if(iguais) printf("Verificacao: Todas as posicoes sao IGUAIS.\n");
    else printf("Verificacao: As posicoes sao DIFERENTES (Inconsistencia detectada).\n");

    shmctl(segmento, IPC_RMID, 0);
    return 0;
}