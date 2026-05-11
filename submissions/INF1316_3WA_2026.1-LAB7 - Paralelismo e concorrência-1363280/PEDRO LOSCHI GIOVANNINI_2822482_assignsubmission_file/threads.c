#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define DEFAULT_WORKERS 10

int vetor[TAM];

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_main = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_threads = PTHREAD_COND_INITIALIZER;

int prontas = 0;
int liberar = 0;
int nworkers_global = 0;

typedef struct {
    int id;
    double tempo_ms;
} ThreadInfo;

double diferenca_ms(struct timeval ini, struct timeval fim) {
    return (fim.tv_sec - ini.tv_sec) * 1000.0 +
           (fim.tv_usec - ini.tv_usec) / 1000.0;
}

void *trabalhador(void *arg) {
    ThreadInfo *info = (ThreadInfo *)arg;
    struct timeval ini, fim;

    pthread_mutex_lock(&mutex);

    prontas++;

    if (prontas == nworkers_global) {
        pthread_cond_signal(&cond_main);
    }

    while (!liberar) {
        pthread_cond_wait(&cond_threads, &mutex);
    }

    pthread_mutex_unlock(&mutex);

    gettimeofday(&ini, NULL);

    for (int i = 0; i < TAM; i++) {
        vetor[i] = vetor[i] * 2 + 2;
    }

    gettimeofday(&fim, NULL);

    info->tempo_ms = diferenca_ms(ini, fim);

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    int nworkers = DEFAULT_WORKERS;

    if (argc > 1) {
        nworkers = atoi(argv[1]);
        if (nworkers <= 0) {
            printf("Numero de trabalhadores invalido.\n");
            return 1;
        }
    }

    nworkers_global = nworkers;

    for (int i = 0; i < TAM; i++) {
        vetor[i] = 5;
    }

    pthread_t *threads = malloc(nworkers * sizeof(pthread_t));
    ThreadInfo *infos = malloc(nworkers * sizeof(ThreadInfo));

    if (threads == NULL || infos == NULL) {
        printf("Erro ao alocar estruturas auxiliares.\n");
        return 1;
    }

    for (int i = 0; i < nworkers; i++) {
        infos[i].id = i;
        infos[i].tempo_ms = 0.0;

        if (pthread_create(&threads[i], NULL, trabalhador, &infos[i]) != 0) {
            printf("Erro ao criar thread.\n");
            free(threads);
            free(infos);
            return 1;
        }
    }

    pthread_mutex_lock(&mutex);

    while (prontas < nworkers) {
        pthread_cond_wait(&cond_main, &mutex);
    }

    liberar = 1;
    pthread_cond_broadcast(&cond_threads);

    pthread_mutex_unlock(&mutex);

    for (int i = 0; i < nworkers; i++) {
        pthread_join(threads[i], NULL);
    }

    int todos_iguais = 1;
    for (int i = 1; i < TAM; i++) {
        if (vetor[i] != vetor[0]) {
            todos_iguais = 0;
            break;
        }
    }

    double maior_tempo = 0.0;
    double soma_tempos = 0.0;

    for (int i = 0; i < nworkers; i++) {
        soma_tempos += infos[i].tempo_ms;
        if (infos[i].tempo_ms > maior_tempo) {
            maior_tempo = infos[i].tempo_ms;
        }
    }

    printf("=== THREADS ===\n");
    printf("Numero de threads trabalhadoras: %d\n", nworkers);
    printf("Valor final em vetor[0]: %d\n", vetor[0]);
    printf("Todas as posicoes sao iguais? %s\n", todos_iguais ? "SIM" : "NAO");
    printf("Tempo maximo de trabalho (sem criacao/termino): %.3f ms\n", maior_tempo);
    printf("Tempo medio de trabalho: %.3f ms\n", soma_tempos / nworkers);

    free(threads);
    free(infos);

    return 0;
}