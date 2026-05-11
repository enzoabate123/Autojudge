#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <stdlib.h>

#define N1 10000
#define N2 100000
#define NUM_PROC 10

void executa(int tamanho) {
    int *vetor = mmap(NULL, tamanho * sizeof(int),
                      PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_ANONYMOUS,
                      -1, 0);

    // inicializa com 1
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = 1;
    }

    // cria 10 processos irmãos
    for (int p = 0; p < NUM_PROC; p++) {
        if (fork() == 0) {
            for (int i = 0; i < tamanho; i++) {
                vetor[i] = vetor[i] * 2 + 2;
            }
            return;
        }
    }

    // pai espera todos
    for (int i = 0; i < NUM_PROC; i++) {
        wait(NULL);
    }

    // validação automática
    int ok = 1;
    for (int i = 1; i < tamanho; i++) {
        if (vetor[i] != vetor[0]) {
            ok = 0;
            break;
        }
    }

    printf("Tamanho %d -> ", tamanho);
    if (ok)
        printf("Todos iguais (valor = %d)\n", vetor[0]);
    else
        printf("Valores diferentes detectados\n");

    munmap(vetor, tamanho * sizeof(int));
}

int main() {
    executa(N1);
    executa(N2);
    return 0;
}