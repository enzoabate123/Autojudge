#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    int shmid;
    int *n;
    pid_t pid1, pid2, pid3;

    shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    n = (int *)shmat(shmid, 0, 0);
    if (n == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, 0);
        return 1;
    }

    *n = 1;

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork filho1");
        shmdt(n);
        shmctl(shmid, IPC_RMID, 0);
        return 1;
    }
    if (pid1 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n += 1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("fork filho2");
        waitpid(pid1, NULL, 0);
        shmdt(n);
        shmctl(shmid, IPC_RMID, 0);
        return 1;
    }
    if (pid2 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n += 10;
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid3 = fork();
    if (pid3 < 0) {
        perror("fork filho3");
        waitpid(pid1, NULL, 0);
        waitpid(pid2, NULL, 0);
        shmdt(n);
        shmctl(shmid, IPC_RMID, 0);
        return 1;
    }
    if (pid3 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n += 100;
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    printf("processo pai, pid=%d, n final compartilhado=%d\n", getpid(), *n);

    shmdt(n);
    shmctl(shmid, IPC_RMID, 0);
    return 0;
}
