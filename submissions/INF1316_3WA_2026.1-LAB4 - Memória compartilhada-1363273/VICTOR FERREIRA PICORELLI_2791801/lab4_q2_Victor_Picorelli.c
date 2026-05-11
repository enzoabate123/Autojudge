#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>

void teste(int tam) {
    int shmid;
    int *vetor;
    int i, j;
    int iguais = 1;

    shmid = shmget(IPC_PRIVATE, tam * sizeof(int), IPC_CREAT | 0666);
    vetor = (int *) shmat(shmid, NULL, 0);

    for (i = 0; i < tam; i++) {
        vetor[i] = 1;
    }

    for (i = 0; i < 10; i++) {
        if (fork() == 0) {
            for (j = 0; j < tam; j++) {
                vetor[j] = vetor[j] * 2 + 2;
            }
            exit(0);
        }
    }

    for (i = 0; i < 10; i++) {
        wait(NULL);
    }

    for (i = 1; i < tam; i++) {
        if (vetor[i] != vetor[0]) {
            iguais = 0;
            break;
        }
    }

    printf("Teste com %d posicoes:\n", tam);
    printf("Primeiro valor: %d\n", vetor[0]);

    if (iguais) {
        printf("Todas as posicoes ficaram iguais.\n");
    } else {
        printf("As posicoes ficaram diferentes.\n");
    }

    shmdt(vetor);
    shmctl(shmid, IPC_RMID, NULL);
}

int main() {
    teste(10000);
    teste(100000);
    return 0;
}