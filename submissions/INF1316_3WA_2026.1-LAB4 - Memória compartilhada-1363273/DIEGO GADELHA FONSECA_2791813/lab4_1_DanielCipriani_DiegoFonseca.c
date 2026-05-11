#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/ipc.h>

int main() {
    // Criação do segmento de memória compartilhada (tamanho de um int)
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    int *n = (int *)shmat(shmid, NULL, 0);
    
    *n = 1; // Inicialização
    pid_t pid;

    for (int f = 1; f <= 3; f++) {
        pid = fork();
        if (pid == 0) {
            int incremento = (f == 1) ? 1 : (f == 2) ? 10 : 100;
            for (int i = 0; i < 1000; i++) {
                *n += incremento;
            }
            printf("Filho %d finalizado. n atual = %d\n", f, *n);
            exit(0);
        }
    }

    for (int i = 0; i < 3; i++) wait(NULL);

    printf("Valor final de n na memoria compartilhada: %d\n", *n);

    shmdt(n);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}

#define SIZE 10000 // Mude para 100000 no segundo teste

int parte2() {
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