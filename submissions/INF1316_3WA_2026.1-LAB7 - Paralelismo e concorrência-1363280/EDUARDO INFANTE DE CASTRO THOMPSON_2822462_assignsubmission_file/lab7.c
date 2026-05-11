#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/time.h>
#include <pthread.h>

#define N 10000
#define WORKERS 10

int *vetor; // usado pelas threads

// ====================== FUNÇÕES AUXILIARES ======================

void init_vetor(int *v) {
    for (int i = 0; i < N; i++) v[i] = 5;
}

int verifica(int *v) {
    for (int i = 1; i < N; i++) {
        if (v[i] != v[0]) return 0;
    }
    return 1;
}

double tempo(struct timeval inicio, struct timeval fim) {
    return (fim.tv_sec - inicio.tv_sec) +
           (fim.tv_usec - inicio.tv_usec) / 1000000.0;
}

// ====================== PROCESSOS ======================

void worker_processo(int *v) {
    for (int i = 0; i < N; i++) {
        v[i] = v[i] * 2 + 2;
    }
    exit(0);
}

void executa_processos() {
    int shmid = shmget(IPC_PRIVATE, N * sizeof(int), IPC_CREAT | 0666);
    int *v = (int *) shmat(shmid, NULL, 0);

    init_vetor(v);

    pid_t filhos[WORKERS];

    struct timeval t1, t2;

    gettimeofday(&t1, NULL);

    for (int i = 0; i < WORKERS; i++) {
        if ((filhos[i] = fork()) == 0) {
            worker_processo(v);
        }
    }

    for (int i = 0; i < WORKERS; i++) {
        wait(NULL);
    }

    gettimeofday(&t2, NULL);

    printf("Processos:\n");
    printf("Tempo: %f segundos\n", tempo(t1, t2));
    printf("Vetor consistente? %s\n", verifica(v) ? "SIM" : "NAO");

    shmdt(v);
    shmctl(shmid, IPC_RMID, NULL);
}

// ====================== THREADS ======================

void *worker_thread(void *arg) {
    for (int i = 0; i < N; i++) {
        vetor[i] = vetor[i] * 2 + 2;
    }
    return NULL;
}

void executa_threads() {
    pthread_t threads[WORKERS];

    vetor = malloc(N * sizeof(int));
    init_vetor(vetor);

    struct timeval t1, t2;

    gettimeofday(&t1, NULL);

    for (int i = 0; i < WORKERS; i++) {
        pthread_create(&threads[i], NULL, worker_thread, NULL);
    }

    for (int i = 0; i < WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }

    gettimeofday(&t2, NULL);

    printf("\nThreads:\n");
    printf("Tempo: %f segundos\n", tempo(t1, t2));
    printf("Vetor consistente? %s\n", verifica(vetor) ? "SIM" : "NAO");

    free(vetor);
}

// ====================== MAIN ======================

int main() {
    executa_processos();
    executa_threads();
    return 0;
}