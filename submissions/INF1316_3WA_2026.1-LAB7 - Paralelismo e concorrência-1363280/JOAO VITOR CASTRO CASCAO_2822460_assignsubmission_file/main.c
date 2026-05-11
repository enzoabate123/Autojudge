#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>

#define SIZE 10000
#define WORKERS 10

void process_task(int *vector) {
    for (int i = 0; i < SIZE; i++) {
        vector[i] = (vector[i] * 2) + 2;
    }
}

int main() {
    int vector[SIZE];
    for (int i = 0; i < SIZE; i++) vector[i] = 5;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for (int i = 0; i < WORKERS; i++) {
        pid_t pid = fork();
        if (pid == 0) { // Processo Filho
            process_task(vector);
            exit(0); 
        }
    }

    while (wait(NULL) > 0); // Espera todos os filhos

    gettimeofday(&end, NULL);
    long seconds = end.tv_sec - start.tv_sec;
    long micros = end.tv_usec - start.tv_usec;
    double elapsed = seconds + micros*1e-6;

    printf("Processos - Tempo: %.6f s\n", elapsed);
    
    // Verificação (Spoiler: será 5 ou o valor de apenas uma rodada local)
    printf("Posição [0]: %d\n", vector[0]); 
    return 0;
}