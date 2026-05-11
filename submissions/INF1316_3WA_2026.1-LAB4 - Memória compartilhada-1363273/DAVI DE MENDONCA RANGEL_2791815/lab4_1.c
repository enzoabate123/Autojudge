#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main(void) {
    int n_id = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int *p = (int *)shmat(n_id, 0, 0);
    *p = 1;

    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) *p += 1;
        exit(0);
    }
    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) *p += 10;
        exit(0);
    }
    if (fork() == 0) {
        for (int i = 0; i < 1000; i++) *p += 100;
        exit(0);
    }

    for (int i = 0; i < 3; i++) wait(NULL);

    printf("valor final na memoria compartilhada: %d\n", *p);

    shmdt(p);
    shmctl(n_id, IPC_RMID, 0);
    return 0;
}