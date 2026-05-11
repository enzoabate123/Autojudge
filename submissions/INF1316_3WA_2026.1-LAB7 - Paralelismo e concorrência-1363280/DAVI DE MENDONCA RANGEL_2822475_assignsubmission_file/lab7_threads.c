#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <pthread.h>

#define EVER ;;
#define NUM_THREADS 10

int vetor[10000];

void* alteraVetor(void* theadid){
    struct timeval inicio, fim;
    gettimeofday(&inicio, NULL);

    for (int j = 0; j < 10000; j++) {
        vetor[j] = (vetor[j] * 2) + 2;
    }

    gettimeofday(&fim, NULL);
    double tempo = (fim.tv_sec - inicio.tv_sec) + (fim.tv_usec - inicio.tv_usec) / 1000000.0;
    long tid = (long)theadid;
    printf("Tempo do processo %ld: %f seg\n", tid, tempo);

    return NULL;
}

int main(void){
    for (int i=0;i<10000;i++){
        vetor[i] = 5;
    }
    
    pthread_t threads[NUM_THREADS];
    int t;
    for(t=0;t < NUM_THREADS;t++)
    {
        printf("Creating thread %d\n", t);
        pthread_create(&threads[t], NULL, alteraVetor, (void *)t);
    }
    for(t=0; t < NUM_THREADS; t++) pthread_join(threads[t],NULL);

    int integridade = 1;
    int valor_base = vetor[0];
    
    for (int i = 1; i < 10000; i++) {
        if (vetor[i] != valor_base) {
            integridade = 0;
            break;
        }
    }
    if (integridade) printf("\nTodas as posicoes tem o mesmo valor: %d\n", valor_base); else printf("\nInconsistencia detectada! As posicoes tem valores diferentes.\n");

    return 0;
}