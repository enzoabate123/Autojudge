#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/shm.h>

#define SIZE 100000

int main() {
    int shmid = shmget(IPC_PRIVATE, SIZE * sizeof(int), IPC_CREAT | 0666);
    int *vetor = (int *)shmat(shmid, NULL, 0);

    for (int i = 0; i < SIZE; i++) vetor[i] = 1;

    for (int p = 0; p < 10; p++) {
        if (fork() == 0) {
            for (int i = 0; i < SIZE; i++) {
                vetor[i] = (vetor[i] * 2) + 2;
            }
            exit(0);
        }
    }

    for (int i = 0; i < 10; i++) wait(NULL);

    // Validação automática
    int erros = 0;
    int primeiro_valor = vetor[0];
    for (int i = 0; i < SIZE; i++) {
        if (vetor[i] != primeiro_valor) erros++;
    }

    printf("Tamanho: %d | Erros de consistencia: %d\n", SIZE, erros);
    printf("Valor da primeira posicao: %d\n", vetor[0]);

    shmdt(vetor);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}