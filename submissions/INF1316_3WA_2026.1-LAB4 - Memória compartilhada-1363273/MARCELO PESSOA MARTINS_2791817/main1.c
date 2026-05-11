#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <sys/ipc.h>

int main() {
    int *n, j = 1;
    int segmento = shmget (IPC_PRIVATE, sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    n = (int *) shmat (segmento, 0, 0);
    *n = 1;

    for(int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) { 
            perror("Falha no fork");
            exit(1);
        }
        else if (pid > 0) { // PAI
            j *= 10;
        }
        else { // FILHO
            for(int k = 0; k < 1000; k++) {
                *n += j;
                //printf("processo filho%d, pid=%d, n=%d iteracao %d\n", i+1, getpid(), n, k);
            }
            printf("processo filho%d, pid=%d, n=%d\n", i+1, getpid(), *n);
            shmdt(n);
            exit(0);
        }
    }
    while(wait(NULL) != -1);
    shmdt(n);
    shmctl(segmento, IPC_RMID, NULL);
    return 0;
}