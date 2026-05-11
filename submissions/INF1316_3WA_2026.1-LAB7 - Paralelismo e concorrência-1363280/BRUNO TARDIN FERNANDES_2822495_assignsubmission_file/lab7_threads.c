/*
 * Lab 7 - Paralelismo e Concorrência
 * Versão com threads
 *
 * Compilar:
 * gcc -O2 -pthread lab7_threads.c -o lab7_threads
 *
 * Executar:
 * ./lab7_threads 10
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define VALOR_INICIAL 5

int *vetor;
int trabalhadores = 10;

/* Controle para não contar criacao e termino */
pthread_mutex_t mutex_controle = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_inicio = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_fim = PTHREAD_COND_INITIALIZER;

int pode_comecar = 0;
int concluidas = 0;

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

/* Calcula o valor esperado sem corrida */
long long valor_esperado(int trabalhadores) {
    long long x = VALOR_INICIAL;
    for (int i = 0; i < trabalhadores; i++) {
        x = 2 * x + 2;
    }
    return x;
}

void *worker(void *arg) {
    (void)arg;

    /* Espera a largada do programa */
    pthread_mutex_lock(&mutex_controle);
    while (!pode_comecar) {
        pthread_cond_wait(&cond_inicio, &mutex_controle);
    }
    pthread_mutex_unlock(&mutex_controle);

    /*
     * Região crítica sem sincronização:
     * várias threads modificam as mesmas posições ao mesmo tempo.
     * Isso gera condição de corrida.
     */
    for (int i = 0; i < TAM; i++) {
        int temp = vetor[i];   /* leitura */
        temp = temp * 2 + 2;   /* cálculo */
        vetor[i] = temp;       /* escrita */
    }

    /* Avisa que terminou */
    pthread_mutex_lock(&mutex_controle);
    concluidas++;
    pthread_cond_signal(&cond_fim);
    pthread_mutex_unlock(&mutex_controle);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        trabalhadores = atoi(argv[1]);
        if (trabalhadores <= 0) {
            fprintf(stderr, "Numero de trabalhadores invalido.\n");
            return 1;
        }
    }

    vetor = malloc(TAM * sizeof(int));
    if (vetor == NULL) {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < TAM; i++) {
        vetor[i] = VALOR_INICIAL;
    }

    pthread_t *threads = malloc(trabalhadores * sizeof(pthread_t));
    if (threads == NULL) {
        perror("malloc threads");
        free(vetor);
        return 1;
    }

    /* Cria todas as threads antes de iniciar a medição */
    for (int i = 0; i < trabalhadores; i++) {
        if (pthread_create(&threads[i], NULL, worker, NULL) != 0) {
            fprintf(stderr, "Erro ao criar thread %d\n", i);
            free(threads);
            free(vetor);
            return 1;
        }
    }

    struct timeval inicio, fim;

    /* Inicia a medição depois que todas já existem */
    gettimeofday(&inicio, NULL);

    pthread_mutex_lock(&mutex_controle);
    pode_comecar = 1;
    pthread_cond_broadcast(&cond_inicio);
    pthread_mutex_unlock(&mutex_controle);

    /* Espera só o fim da computação, sem contar join */
    pthread_mutex_lock(&mutex_controle);
    while (concluidas < trabalhadores) {
        pthread_cond_wait(&cond_fim, &mutex_controle);
    }
    pthread_mutex_unlock(&mutex_controle);

    gettimeofday(&fim, NULL);

    int iguais = todas_iguais(vetor, TAM);
    int min = vetor[0], max = vetor[0];

    for (int i = 1; i < TAM; i++) {
        if (vetor[i] < min) min = vetor[i];
        if (vetor[i] > max) max = vetor[i];
    }

    long long esperado = valor_esperado(trabalhadores);

    printf("=== THREADS ===\n");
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

    /* Join fora da medição */
    for (int i = 0; i < trabalhadores; i++) {
        pthread_join(threads[i], NULL);
    }

    free(threads);
    free(vetor);

    return 0;
}