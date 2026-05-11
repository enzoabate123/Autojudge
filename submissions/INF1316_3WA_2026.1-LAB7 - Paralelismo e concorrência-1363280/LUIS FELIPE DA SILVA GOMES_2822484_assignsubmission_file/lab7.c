#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define TAM 10000
#define MAX_PROC 100

typedef struct {
    int start;
    int done[MAX_PROC];
    int v[TAM];
} Shared;

void worker(Shared *m, int id) {
    while (m->start == 0) {
        usleep(100);
    }

    for (int i = 0; i < TAM; i++) {
        m->v[i] = m->v[i] * 2 + 2;
    }

    m->done[id] = 1;
    _exit(0);
}

double tempo_ms(struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 + (b.tv_usec - a.tv_usec) / 1000.0;
}

int main(int argc, char *argv[]) {
    int n = 10;
    if (argc > 1) {
        n = atoi(argv[1]);
    }

    int shmid = shmget(IPC_PRIVATE, sizeof(Shared), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    Shared *m = (Shared *) shmat(shmid, NULL, 0);

    m->start = 0;

    for (int i = 0; i < n; i++) {
        m->done[i] = 0;
    }

    for (int i = 0; i < TAM; i++) {
        m->v[i] = 5;
    }

    pid_t pids[MAX_PROC];

    for (int i = 0; i < n; i++) {
        pids[i] = fork();
        if (pids[i] == 0) {
            worker(m, i);
        }
    }

    struct timeval ini, fim;
    gettimeofday(&ini, NULL);
    m->start = 1;

    int ok;
    do {
        ok = 1;
        for (int i = 0; i < n; i++) {
            if (m->done[i] == 0) {
                ok = 0;
                break;
            }
        }
    } while (!ok);

    gettimeofday(&fim, NULL);

    for (int i = 0; i < n; i++) {
        waitpid(pids[i], NULL, 0);
    }

    int iguais = 1;
    for (int i = 1; i < TAM; i++) {
        if (m->v[i] != m->v[0]) {
            iguais = 0;
            break;
        }
    }

    int esperado = 5;
    for (int i = 0; i < n; i++) {
        esperado = esperado * 2 + 2;
    }

    printf("Tempo: %.3f\n", tempo_ms(ini, fim));

    shmdt(m);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}