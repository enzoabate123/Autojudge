#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/time.h>

#define EVER ;;

void cria_filho(pid_t* filho, int* vetor){
    *filho = fork();
    
    if (*filho < 0){
        printf("erro\n");
        exit(1);
    }
    else if (*filho == 0){
        struct timeval inicio, fim;
        gettimeofday(&inicio, NULL);

        for (int j = 0; j < 10000; j++) {
            vetor[j] = (vetor[j] * 2) + 2;
        }

        gettimeofday(&fim, NULL);
        double tempo = (fim.tv_sec - inicio.tv_sec) + (fim.tv_usec - inicio.tv_usec) / 1000000.0;
        printf("Tempo do processo %d: %f seg\n", getpid(), tempo);
        
        exit(0);
    }
}


int main(void){
    int segmento = shmget(IPC_PRIVATE, 10000 * sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int *vetor = (int *)shmat(segmento, 0, 0);

    for (int i=0;i<10000;i++){
        vetor[i] = 5;
    }

    pid_t filhos[10];
    for(int i = 0; i < 10; i++) {
        cria_filho(&filhos[i], vetor);
    }

    for(int i = 0; i < 10; i++) {
        wait(NULL);
    }

    int integridade = 1;
    int valor_base = vetor[0];
    
    for (int i = 1; i < 10000; i++) {
        if (vetor[i] != valor_base) {
            integridade = 0;
            break;
        }
    }
    if (integridade) printf("\nTodas as posicoes tem o mesmo valor: %d\n", valor_base); else printf("\nInconsistencia detectada! As posicoes tem valores diferentes.\n");
    
    shmdt(vetor);
    shmctl(segmento, IPC_RMID, NULL);

    return 0;
}