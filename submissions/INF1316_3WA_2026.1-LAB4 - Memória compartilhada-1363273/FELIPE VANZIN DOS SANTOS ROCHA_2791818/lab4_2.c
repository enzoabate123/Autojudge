#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <stdbool.h>

#define TAMANHO 100000

int main() 
{
    int segmento, *vetor;
    segmento = shmget(IPC_PRIVATE, TAMANHO * sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    vetor = (int *) shmat(segmento, 0, 0);

    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = 1;
    }

    for (int i = 0; i < 10; i++) {
        if (fork() == 0) {
            for (int j = 0; j < TAMANHO; j++) {
                vetor[j] = (vetor[j] * 2) + 2;
            }
            exit(0); 
        }
    }

    for (int i = 0; i < 10; i++) {
        wait(NULL);
    }

    bool todos_iguais = true;
    int valor_referencia = vetor[0];

    for (int i = 1; i < TAMANHO; i++) {
        if (vetor[i] != valor_referencia) {
            todos_iguais = false;
            break;
        }
    }

    if (todos_iguais) {
        printf("Vetor consistente! Todas as %d posicoes tem o valor: %d\n", TAMANHO, valor_referencia);
    } else {
        printf("Inconsistencia detectada! As posicoes tem valores diferentes.\n");
        printf("Exemplo: posicao 0 = %d, posicao final = %d\n", valor_referencia, vetor[TAMANHO - 1]);
    }

    shmdt(vetor);
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}