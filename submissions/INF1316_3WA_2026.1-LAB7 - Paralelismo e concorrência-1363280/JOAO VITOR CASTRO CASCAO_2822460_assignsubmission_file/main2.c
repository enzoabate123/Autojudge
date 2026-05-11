#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define SIZE 10000
#define WORKERS 10

int vector[SIZE];

void* thread_task(void* arg) {
    for (int i = 0; i < SIZE; i++) {
        vector[i] = (vector[i] * 2) + 2;
    }
    return NULL;
}

int main() {
    for (int i = 0; i < SIZE; i++) vector[i] = 5;
    pthread_t threads[WORKERS];

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for (int i = 0; i < WORKERS; i++) {
        pthread_create(&threads[i], NULL, thread_task, NULL);
    }

    for (int i = 0; i < WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }

    gettimeofday(&end, NULL);
    
    // Verificação automática
    int consistent = 1;
    for (int i = 1; i < SIZE; i++) {
        if (vector[i] != vector[0]) {
            consistent = 0;
            break;
        }
    }

    printf("Threads - Tempo: %.6f s\n", (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)*1e-6);
    printf("Valores consistentes? %s | Valor final [0]: %d\n", consistent ? "Sim" : "Não", vector[0]);

    return 0;
}