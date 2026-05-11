#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/stat.h>

int main() {
    pid_t pid_filho, pid_filho2, pid_filho3;
    int i;

    // Cria segmento de memória compartilhada para um int
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    // Anexa o segmento ao espaço de endereçamento do processo
    int *n = (int *) shmat(shmid, NULL, 0);
    if (n == (int *) -1) {
        perror("shmat");
        exit(1);
    }

    *n = 1; // Inicializa n na memória compartilhada

    pid_filho = fork();
    if (pid_filho == 0) {
        i = 0;
        while (i < 1000) {
            *n += 1;
            i++;
        }
        printf("Somei 1000 a n\n");
        printf("Filho 1 PID = %d n = %d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid_filho2 = fork();
    if (pid_filho2 == 0) {
        i = 0;
        while (i < 1000) {
            *n += 10;
            i++;
        }
        printf("Somei 10000 a n\n");
        printf("Filho 2 PID = %d n = %d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid_filho3 = fork();
    if (pid_filho3 == 0) {
        i = 0;
        while (i < 1000) {
            *n += 100;
            i++;
        }
        printf("Somei 100000 a n\n");
        printf("Filho 3 PID = %d n = %d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    for (i = 0; i < 3; i++) {
        wait(NULL);
    }

    printf("Pai termina. n final = %d\n", *n);

    // Desanexa e remove o segmento compartilhado
    shmdt(n);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}