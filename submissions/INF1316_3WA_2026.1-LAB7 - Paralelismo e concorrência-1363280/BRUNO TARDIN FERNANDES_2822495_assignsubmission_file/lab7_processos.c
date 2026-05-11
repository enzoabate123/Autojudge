/*
 * Lab 7 - Paralelismo e Concorrência
 * Versão com processos
 *
 * Compilar:
 * gcc -O2 lab7_processos.c -o lab7_processos
 *
 * Executar:
 * ./lab7_processos 10
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/wait.h>

#define TAM 10000
#define VALOR_INICIAL 5

/* Função para calcular tempo em microssegundos */
long long tempo_us(struct timeval inicio, struct timeval fim) {
    return (fim.tv_sec - inicio.tv_sec) * 1000000LL +
           (fim.tv_usec - inicio.tv_usec);
}

/* Verifica se todas as posições do vetor têm o mesmo valor */
int todas_iguais(int *v, int n) {
    for (int i = 1; i < n; i++) {
        if (v[i] != v[0]) {
            return 0;
        }
    }
    return 1;
}

/* Calcula o valor esperado se todas as 10 atualizações forem aplicadas corretamente */
long long valor_esperado(int trabalhadores) {
    long long x = VALOR_INICIAL;
    for (int i = 0; i < trabalhadores; i++) {
        x = 2 * x + 2;
    }
    return x;
}

int main(int argc, char *argv[]) {
    int trabalhadores = 10;

    if (argc > 1) {
        trabalhadores = atoi(argv[1]);
        if (trabalhadores <= 0) {
            fprintf(stderr, "Numero de trabalhadores invalido.\n");
            return 1;
        }
    }

    /* Vetor em memória compartilhada entre processos */
    int *vetor = mmap(NULL,
                      TAM * sizeof(int),
                      PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_ANONYMOUS,
                      -1,
                      0);

    if (vetor == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    /* Inicializa vetor */
    for (int i = 0; i < TAM; i++) {
        vetor[i] = VALOR_INICIAL;
    }

    /* Pipe de largada: todos os filhos ficam bloqueados até o pai liberar */
    int pipe_inicio[2];
    if (pipe(pipe_inicio) == -1) {
        perror("pipe inicio");
        munmap(vetor, TAM * sizeof(int));
        return 1;
    }

    /* Pipe de término: cada filho avisa quando terminou a computação */
    int pipe_fim[2];
    if (pipe(pipe_fim) == -1) {
        perror("pipe fim");
        close(pipe_inicio[0]);
        close(pipe_inicio[1]);
        munmap(vetor, TAM * sizeof(int));
        return 1;
    }

    for (int p = 0; p < trabalhadores; p++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            /* FILHO */

            /* Fecha extremos que ele não usa */
            close(pipe_inicio[1]);
            close(pipe_fim[0]);

            /* Espera o pai liberar o início da medição */
            char token_inicio;
            if (read(pipe_inicio[0], &token_inicio, 1) != 1) {
                perror("read inicio");
                _exit(1);
            }

            /*
             * Região crítica sem sincronização:
             * vários processos modificam as mesmas posições ao mesmo tempo.
             * Isso gera condição de corrida.
             */
            for (int i = 0; i < TAM; i++) {
                int temp = vetor[i];   /* leitura */
                temp = temp * 2 + 2;   /* cálculo */
                vetor[i] = temp;       /* escrita */
            }

            /* Avisa ao pai que terminou a computação */
            char token_fim = 'X';
            if (write(pipe_fim[1], &token_fim, 1) != 1) {
                perror("write fim");
                _exit(1);
            }

            close(pipe_inicio[0]);
            close(pipe_fim[1]);
            _exit(0);
        }
    }

    /* PAI */

    close(pipe_inicio[0]);
    close(pipe_fim[1]);

    struct timeval inicio, fim;

    /* Começa a contar só depois de todos os processos já terem sido criados */
    gettimeofday(&inicio, NULL);

    /* Libera todos para começarem "juntos" */
    for (int i = 0; i < trabalhadores; i++) {
        char token = 'S';
        if (write(pipe_inicio[1], &token, 1) != 1) {
            perror("write inicio");
            return 1;
        }
    }

    /* Espera apenas o fim da computação, sem contar wait() */
    for (int i = 0; i < trabalhadores; i++) {
        char token;
        if (read(pipe_fim[0], &token, 1) != 1) {
            perror("read fim");
            return 1;
        }
    }

    gettimeofday(&fim, NULL);

    /* Agora faz a análise automática */
    int iguais = todas_iguais(vetor, TAM);
    int min = vetor[0], max = vetor[0];

    for (int i = 1; i < TAM; i++) {
        if (vetor[i] < min) min = vetor[i];
        if (vetor[i] > max) max = vetor[i];
    }

    long long esperado = valor_esperado(trabalhadores);

    printf("=== PROCESSOS ===\n");
    printf("Trabalhadores: %d\n", trabalhadores);
    printf("Tempo (sem criacao e sem termino): %lld us\n", tempo_us(inicio, fim));
    printf("Todas as posicoes iguais? %s\n", iguais ? "SIM" : "NAO");
    printf("Primeira posicao: %d\n", vetor[0]);
    printf("Minimo no vetor: %d\n", min);
    printf("Maximo no vetor: %d\n", max);
    printf("Valor esperado sem corrida: %lld\n", esperado);

    if (iguais && vetor[0] == esperado) {
        printf("Resultado correto.\n");
    } else if (iguais) {
        printf("Todas ficaram iguais, mas o valor final nao foi o esperado.\n");
        printf("Isso indica perda uniforme de atualizacoes por condicao de corrida.\n");
    } else {
        printf("Resultado incorreto e inconsistente entre posicoes.\n");
        printf("Isso evidencia condicao de corrida.\n");
    }

    /* Só agora espera os processos terminarem, fora da medição */
    for (int i = 0; i < trabalhadores; i++) {
        wait(NULL);
    }

    close(pipe_inicio[1]);
    close(pipe_fim[0]);
    munmap(vetor, TAM * sizeof(int));

    return 0;
}