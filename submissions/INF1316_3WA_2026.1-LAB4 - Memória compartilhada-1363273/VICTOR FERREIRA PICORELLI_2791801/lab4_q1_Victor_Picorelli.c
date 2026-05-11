#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    int shmid;
    int *n;

    shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    n = (int *) shmat(shmid, NULL, 0);

    *n = 1;

    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
        exit(0);
    }

    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 10;
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
        exit(0);
    }

    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 100;
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
        exit(0);
    }

    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("processo pai, pid=%d, n=%d\n", getpid(), *n);

    shmdt(n);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}