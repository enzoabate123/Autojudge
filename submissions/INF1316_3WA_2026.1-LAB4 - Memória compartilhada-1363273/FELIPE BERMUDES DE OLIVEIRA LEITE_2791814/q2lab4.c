//Felipe Bermudes
//2421786

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

#define TAMANHO 10000 

int main() {
    // Aloca a memória compartilhada para o vetor inteiro
    int segmento = shmget(IPC_PRIVATE, TAMANHO * sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int *vetor = (int*) shmat(segmento, 0, 0);

    // inicializa todas as posições com 1
    for(int i = 0; i < TAMANHO; i++) {
        vetor[i] = 1;
    }

    // Cria 10 trabalhadores irmãos
    for(int w = 0; w < 10; w++) {
        if(fork() == 0) {
            // procsso pra cada filho
            for(int i = 0; i < TAMANHO; i++) {
                vetor[i] = (vetor[i] * 2) + 2;
            }
            shmdt(vetor);
            exit(0);
        }
    }

    // pai espera os 10 filhos
    for(int i = 0; i < 10; i++) {
        wait(NULL);
    }

    int todas_iguais = 1;
    int valor_referencia = vetor[0];

    for(int i = 1; i < TAMANHO; i++) {
        if(vetor[i] != valor_referencia) {
            todas_iguais = 0;
            break;
        }
    }

    if(todas_iguais == 1) {
        printf("Todas as posicoes sao iguais.\n");
    } else {
        printf("As posicoes apresentam valores DIFERENTES e inconsistentes.\n");
    }

    shmctl(segmento, IPC_RMID, 0);
    return 0;
}