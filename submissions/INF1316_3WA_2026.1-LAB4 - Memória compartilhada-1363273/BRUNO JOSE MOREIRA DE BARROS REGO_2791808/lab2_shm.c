#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main() {
    int segmento, id1, id2, id3, status;
    int *n;

    segmento = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (segmento == -1) {
        perror("Erro ao alocar memoria compartilhada");
        exit(-1);
    }

    n = (int *) shmat(segmento, 0, 0);
    if (n == (int *) -1) {
        perror("Erro ao anexar memoria compartilhada");
        exit(-1);
    }

    *n = 1;
    printf("Valor inicial de n = %d\n\n", *n);

    id1 = fork();
    if (id1 < 0) { perror("Erro fork"); exit(-1); }
    if (id1 == 0) {
        for (int i = 0; i < 1000; i++)
            *n += 1;
        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    id2 = fork();
    if (id2 < 0) { perror("Erro fork"); exit(-1); }
    if (id2 == 0) {
        for (int i = 0; i < 1000; i++)
            *n += 10;
        printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    id3 = fork();
    if (id3 < 0) { perror("Erro fork"); exit(-1); }
    if (id3 == 0) {
        for (int i = 0; i < 1000; i++)
            *n += 100;
        printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    for (int i = 0; i < 3; i++)
        wait(&status);

    printf("\nProcesso pai, pid=%d, n final=%d\n", getpid(), *n);

    shmdt(n);
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}
