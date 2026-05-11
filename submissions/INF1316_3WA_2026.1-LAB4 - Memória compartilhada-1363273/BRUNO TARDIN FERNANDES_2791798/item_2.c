#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/mman.h>

#define NUM_WORKERS 10

void inicializar_vetor(int *vetor, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = 1;
    }
}

void trabalhador(int *vetor, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = vetor[i] * 2 + 2;
    }
}

void validar_vetor(int *vetor, int tamanho) {
    int todos_iguais = 1;
    int valor_referencia = vetor[0];

    for (int i = 1; i < tamanho; i++) {
        if (vetor[i] != valor_referencia) {
            todos_iguais = 0;
            break;
        }
    }

    if (todos_iguais) {
        printf("Todas as posicoes ficaram iguais. Valor final: %d\n", valor_referencia);
    } else {
        printf("Nem todas as posicoes ficaram iguais.\n");
    }

    printf("Valor teorico esperado sem concorrencia: 3070\n");
}

void executar_teste(int tamanho) {
    printf("\nTeste com vetor de %d posicoes\n", tamanho);

    int *vetor = mmap(NULL, tamanho * sizeof(int),
                      PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_ANONYMOUS,
                      -1, 0);

    if (vetor == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    inicializar_vetor(vetor, tamanho);

    pid_t pids[NUM_WORKERS];

    for (int i = 0; i < NUM_WORKERS; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("fork");
            munmap(vetor, tamanho * sizeof(int));
            exit(1);
        }

        if (pids[i] == 0) {
            trabalhador(vetor, tamanho);
            munmap(vetor, tamanho * sizeof(int));
            exit(0);
        }
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        waitpid(pids[i], NULL, 0);
    }

    validar_vetor(vetor, tamanho);

    munmap(vetor, tamanho * sizeof(int));
}

int main() {
    executar_teste(10000);
    executar_teste(100000);
    return 0;
}