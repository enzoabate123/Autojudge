#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define MAX_THREADS 100

int v[TAM];
int start = 0;
int done[MAX_THREADS];

void *worker(void *arg) {
    int id = *(int *)arg;

    while (start == 0) {
    }

    for (int i = 0; i < TAM; i++) {
        v[i] = v[i] * 2 + 2;
    }

    done[id] = 1;
    return NULL;
}

double tempo_ms(struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 + (b.tv_usec - a.tv_usec) / 1000.0;
}

int main(int argc, char *argv[]) {
    int n = 10;

    if (argc > 1) {
        n = atoi(argv[1]);
    }

    pthread_t th[MAX_THREADS];
    int id[MAX_THREADS];

    for (int i = 0; i < TAM; i++) {
        v[i] = 5;
    }

    for (int i = 0; i < n; i++) {
        done[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        id[i] = i;
        pthread_create(&th[i], NULL, worker, &id[i]);
    }

    struct timeval ini, fim;
    gettimeofday(&ini, NULL);
    start = 1;

    int ok;
    do {
        ok = 1;
        for (int i = 0; i < n; i++) {
            if (done[i] == 0) {
                ok = 0;
                break;
            }
        }
    } while (!ok);

    gettimeofday(&fim, NULL);

    for (int i = 0; i < n; i++) {
        pthread_join(th[i], NULL);
    }

    int iguais = 1;
    for (int i = 1; i < TAM; i++) {
        if (v[i] != v[0]) {
            iguais = 0;
            break;
        }
    }

    int esperado = 5;
    for (int i = 0; i < n; i++) {
        esperado = esperado * 2 + 2;
    }

    printf("Threads: %d\n", n);
    printf("Tempo: %.3f\n", tempo_ms(ini, fim));

    return 0;
}