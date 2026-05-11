#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/stat.h>

int main() {
    int *n;
    int segmento;
    int i;
    pid_t pid;
    pid_t filhos[3];
    segmento = shmget (IPC_PRIVATE, sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    n = (int *) shmat (segmento, 0, 0);
    *n = 1;
    for (i = 0; i < 3; i++) {
        pid = fork();

        if (pid < 0) {
            printf("Erro ao criar processo.\n");
            exit(1);
        }

        if (pid == 0) {

            if (i == 0) {
                for (int j = 0; j < 1000; j++) *n += 1;
                printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
            }
            else if (i == 1) {
                for (int j = 0; j < 1000; j++) *n += 10;
                printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
            }
            else if (i == 2) {
                for (int j = 0; j < 1000; j++) *n += 100;
                printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
            }
            shmdt (n);
            exit(0);
        }
        else {

            filhos[i] = pid;
        }
    }


    for (i = 0; i < 3; i++) {
        waitpid(filhos[i], NULL, 0);
    }

    shmdt (n);
    shmctl (segmento, IPC_RMID, 0);

    return 0;
}