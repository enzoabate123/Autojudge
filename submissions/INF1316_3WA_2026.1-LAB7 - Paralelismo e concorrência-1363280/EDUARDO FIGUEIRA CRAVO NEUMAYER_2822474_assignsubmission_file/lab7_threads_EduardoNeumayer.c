#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define VALOR_INICIAL 5

int *vet;
int nthreads = 10;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_inicio = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_fim = PTHREAD_COND_INITIALIZER;

int liberar = 0;
int concluidas = 0;

double diff_ms(struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 +
           (b.tv_usec - a.tv_usec) / 1000.0;
}

void *trabalhadora(void *arg) {
    (void)arg;

    pthread_mutex_lock(&mutex);
    while (!liberar) {
        pthread_cond_wait(&cond_inicio, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // trabalho: cada thread percorre TODO o vetor
    for (int i = 0; i < TAM; i++) {
        vet[i] = vet[i] * 2 + 2;
    }

    pthread_mutex_lock(&mutex);
    concluidas++;
    if (concluidas == nthreads) {
        pthread_cond_signal(&cond_fim);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc > 1) nthreads = atoi(argv[1]);
    if (nthreads <= 0) {
        fprintf(stderr, "Numero de threads invalido.\n");
        return 1;
    }

    vet = malloc(TAM * sizeof(int));
    if (!vet) {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < TAM; i++) vet[i] = VALOR_INICIAL;

    pthread_t *ths = malloc(nthreads * sizeof(pthread_t));
    if (!ths) {
        perror("malloc");
        free(vet);
        return 1;
    }

    for (int i = 0; i < nthreads; i++) {
        if (pthread_create(&ths[i], NULL, trabalhadora, NULL) != 0) {
            perror("pthread_create");
            free(ths);
            free(vet);
            return 1;
        }
    }

    struct timeval t1, t2;

    pthread_mutex_lock(&mutex);
    gettimeofday(&t1, NULL);
    liberar = 1;
    pthread_cond_broadcast(&cond_inicio);
    while (concluidas < nthreads) {
        pthread_cond_wait(&cond_fim, &mutex);
    }
    gettimeofday(&t2, NULL);
    pthread_mutex_unlock(&mutex);

    int iguais = 1;
    int ref = vet[0];
    int min = vet[0], max = vet[0];

    for (int i = 1; i < TAM; i++) {
        if (vet[i] != ref) iguais = 0;
        if (vet[i] < min) min = vet[i];
        if (vet[i] > max) max = vet[i];
    }

    printf("=== THREADS ===\n");
    printf("Numero de threads: %d\n", nthreads);
    printf("Tempo de execucao (sem criacao/termino): %.3f ms\n", diff_ms(t1, t2));
    printf("Todas as posicoes iguais? %s\n", iguais ? "SIM" : "NAO");
    printf("Primeiro valor: %d\n", ref);
    printf("Minimo: %d | Maximo: %d\n", min, max);

    for (int i = 0; i < nthreads; i++) {
        pthread_join(ths[i], NULL);
    }

    free(ths);
    free(vet);
    return 0;
}