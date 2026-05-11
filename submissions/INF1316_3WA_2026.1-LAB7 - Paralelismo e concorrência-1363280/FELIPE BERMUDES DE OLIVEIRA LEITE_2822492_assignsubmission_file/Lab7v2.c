#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>

#define TAMANHO 10000
#define TRABALHADORES 10

int vetor[TAMANHO];

void* trabalho_da_thread(void* arg) {
    long id = (long)arg;
    struct timeval inicio, fim;
    
    gettimeofday(&inicio, NULL); 

    for(int i = 0; i < TAMANHO; i++) {
        vetor[i] = (vetor[i] * 2) + 2;
    }

    gettimeofday(&fim, NULL); 
    double tempo_execucao = (fim.tv_sec - inicio.tv_sec) + (fim.tv_usec - inicio.tv_usec) / 1000000.0;
    printf("Thread %ld executou em: %f segundos\n", id, tempo_execucao);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[TRABALHADORES];

    for(int i = 0; i < TAMANHO; i++) {
        vetor[i] = 5;
    }
    
    for(long w = 0; w < TRABALHADORES; w++) {
        pthread_create(&threads[w], NULL, trabalho_da_thread, (void*)w);
    }

    for(int i = 0; i < TRABALHADORES; i++) {
        pthread_join(threads[i], NULL);
    }

    int iguais = 1;
    int ref = vetor[0];
    
    for(int i = 1; i < TAMANHO; i++) {
        if(vetor[i] != ref) { iguais = 0; break; }
    }

    if(iguais) printf("Verificacao: Todas as posicoes sao IGUAIS.\n");
    else printf("Verificacao: As posicoes sao DIFERENTES (Inconsistencia detectada).\n");

    return 0;
}