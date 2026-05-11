#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main() 
{
    int segmento, *n;
    pid_t pid1, pid2, pid3;

    segmento = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (segmento < 0) {
        perror("Erro no shmget");
        exit(1);
    }

    n = (int *) shmat(segmento, 0, 0);
    
    if (n == (int *)-1) {
        perror("Erro no shmat");
        exit(1);
    }

    *n = 1; 

    pid1 = fork();
    if (pid1 < 0) {
        perror("Erro no fork 1");
        exit(1);
    } 
    else if (pid1 == 0) { // FILHO 1
        for (int i = 0; i < 1000; i++) {
            *n += 1;
            printf("F1: %d\n", *n);
        }
        printf("Processo Filho 1 finalizado, pid=%d, n=%d\n", getpid(), *n);
        exit(0); 
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("Erro no fork 2");
        exit(1);
    } 
    else if (pid2 == 0) { // FILHO 2
        for (int i = 0; i < 1000; i++) {
            *n += 10;
            printf("F2: %d\n", *n);
        }
        printf("Processo Filho 2 finalizado, pid=%d, n=%d\n", getpid(), *n);
        exit(0); 
    }

    pid3 = fork();
    if (pid3 < 0) {
        perror("Erro no fork 3");
        exit(1);
    } 
    else if (pid3 == 0) { // FILHO 3
        for (int i = 0; i < 1000; i++) {
            *n += 100;
            printf("F3: %d\n", *n);
        }
        printf("Processo Filho 3 finalizado, pid=%d, n=%d\n", getpid(), *n);
        exit(0); 
    }

    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("Processo pai, pid=%d. Valor final de n=%d\n", getpid(), *n);

    shmdt(n);
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}