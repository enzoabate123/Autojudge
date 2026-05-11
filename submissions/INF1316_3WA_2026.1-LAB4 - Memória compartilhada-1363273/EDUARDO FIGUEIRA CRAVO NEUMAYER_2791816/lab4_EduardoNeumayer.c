#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <errno.h>

#define WORKERS 10
#define SMALL_SIZE 10000
#define LARGE_SIZE 100000

static void die(const char *msg) {
    perror(msg);
    exit(1);
}

static int expected_after_updates(int initial, int times) {
    int x = initial;
    for (int i = 0; i < times; i++) {
        x = x * 2 + 2;
    }
    return x;
}

static void run_part1(void) {
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0600);
    if (shmid < 0) die("shmget part1");

    int *n = (int *) shmat(shmid, NULL, 0);
    if (n == (void *) -1) die("shmat part1");

    *n = 1;

    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1 < 0) die("fork filho1");
    if (pid1 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid2 = fork();
    if (pid2 < 0) die("fork filho2");
    if (pid2 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 10;
        }
        printf("processo filho2, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    pid3 = fork();
    if (pid3 < 0) die("fork filho3");
    if (pid3 == 0) {
        for (int i = 0; i < 1000; i++) {
            *n = *n + 100;
        }
        printf("processo filho3, pid=%d, n=%d\n", getpid(), *n);
        shmdt(n);
        exit(0);
    }

    wait(NULL);
    wait(NULL);
    wait(NULL);

    printf("processo pai, pid=%d, n final compartilhado=%d\n", getpid(), *n);
    printf("valor esperado sem condicao de corrida = 111001\n");

    shmdt(n);
    shmctl(shmid, IPC_RMID, NULL);
}

static void worker_vector(int *v, int size) {
    for (int i = 0; i < size; i++) {
        v[i] = v[i] * 2 + 2;
    }
}

static void validate_vector(int *v, int size) {
    int all_equal = 1;
    int first = v[0];
    int min = v[0];
    int max = v[0];
    long long mismatches = 0;

    for (int i = 1; i < size; i++) {
        if (v[i] != first) {
            all_equal = 0;
            mismatches++;
        }
        if (v[i] < min) min = v[i];
        if (v[i] > max) max = v[i];
    }

    printf("validacao: ");
    if (all_equal) {
        printf("todas as %d posicoes ficaram com o mesmo valor (%d)\n", size, first);
    } else {
        printf("nem todas as %d posicoes ficaram iguais\n", size);
        printf("primeiro valor = %d, minimo = %d, maximo = %d, posicoes diferentes do primeiro = %lld\n",
               first, min, max, mismatches);
    }

    printf("valor esperado sem condicao de corrida em todas as posicoes = %d\n",
           expected_after_updates(1, WORKERS));
}

static void run_part2(int size) {
    int shmid = shmget(IPC_PRIVATE, (size_t) size * sizeof(int), IPC_CREAT | 0600);
    if (shmid < 0) die("shmget part2");

    int *v = (int *) shmat(shmid, NULL, 0);
    if (v == (void *) -1) die("shmat part2");

    for (int i = 0; i < size; i++) {
        v[i] = 1;
    }

    for (int p = 0; p < WORKERS; p++) {
        pid_t pid = fork();
        if (pid < 0) die("fork worker");
        if (pid == 0) {
            worker_vector(v, size);
            shmdt(v);
            exit(0);
        }
    }

    for (int p = 0; p < WORKERS; p++) {
        wait(NULL);
    }

    validate_vector(v, size);

    shmdt(v);
    shmctl(shmid, IPC_RMID, NULL);
}

int main(void) {
    setbuf(stdout, NULL);
    printf("========== PARTE 1 ==========""\n");
    run_part1();

    printf("\n========== PARTE 2: vetor com %d posicoes ==========""\n", SMALL_SIZE);
    run_part2(SMALL_SIZE);

    printf("\n========== PARTE 2: vetor com %d posicoes ==========""\n", LARGE_SIZE);
    run_part2(LARGE_SIZE);

    return 0;
}
