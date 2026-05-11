#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main() {
    int segmento = shmget(IPC_PRIVATE, 100000 * sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int *vetor = (int *)shmat(segmento, 0, 0);

    for (int i = 0; i < 100000; i++) vetor[i] = 1;

    for (int i = 0; i < 10; i++) {
        if (fork() == 0) {
            for (int j = 0; j < 100000; j++) {
                vetor[j] = (vetor[j] * 2) + 2;
            }
            shmdt(vetor);
            exit(0);
        }
    }

    for (int i = 0; i < 10; i++) wait(NULL);

    int iguais = 1;
    int valor_referencia = vetor[0];
    for (int i = 1; i < 100000; i++) {
        if (vetor[i] != valor_referencia) {
            iguais = 0;
            break;
        }
    }

    if (iguais) {
        printf("todas as posicoes sao iguais. valor: %d\n", valor_referencia);
    } else {
        printf("existem valores diferentes no vetor.\n");
    }

    shmdt(vetor);
    shmctl(segmento, IPC_RMID, 0);
    return 0;
}