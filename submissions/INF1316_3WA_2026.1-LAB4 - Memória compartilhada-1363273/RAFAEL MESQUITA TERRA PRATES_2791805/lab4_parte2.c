#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define WORKERS 10

static int run_case(int size) {
    int shmid;
    int *vec;
    pid_t pids[WORKERS];
    int status;
    int all_equal = 1;
    int expected;
    int min_val = INT_MAX;
    int max_val = INT_MIN;

    shmid = shmget(IPC_PRIVATE, sizeof(int) * size, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    vec = (int *)shmat(shmid, 0, 0);
    if (vec == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, 0);
        return 1;
    }

    for (int i = 0; i < size; i++) {
        vec[i] = 1;
    }

    for (int w = 0; w < WORKERS; w++) {
        pids[w] = fork();
        if (pids[w] < 0) {
            perror("fork");
            for (int j = 0; j < w; j++) {
                waitpid(pids[j], NULL, 0);
            }
            shmdt(vec);
            shmctl(shmid, IPC_RMID, 0);
            return 1;
        }

        if (pids[w] == 0) {
            for (int i = 0; i < size; i++) {
                vec[i] = vec[i] * 2 + 2;
            }
            shmdt(vec);
            exit(0);
        }
    }

    for (int w = 0; w < WORKERS; w++) {
        waitpid(pids[w], &status, 0);
    }

    for (int i = 1; i < size; i++) {
        if (vec[i] != vec[0]) {
            all_equal = 0;
            break;
        }
    }

    for (int i = 0; i < size; i++) {
        if (vec[i] < min_val) {
            min_val = vec[i];
        }
        if (vec[i] > max_val) {
            max_val = vec[i];
        }
    }

    expected = 3 * (1 << WORKERS) - 2;

    printf("Caso N=%d\n", size);
    printf("  valor esperado sem corrida (10 aplicacoes): %d\n", expected);
    printf("  all_equal: %s\n", all_equal ? "SIM" : "NAO");
    printf("  primeiro valor: %d\n", vec[0]);
    printf("  min=%d max=%d\n", min_val, max_val);
    printf("  amostra [0]=%d [1]=%d [2]=%d [3]=%d [4]=%d\n",
           vec[0], vec[1], vec[2], vec[3], vec[4]);

    shmdt(vec);
    shmctl(shmid, IPC_RMID, 0);
    return 0;
}

int main(void) {
    if (run_case(10000) != 0) {
        return 1;
    }
    printf("\n");
    if (run_case(100000) != 0) {
        return 1;
    }
    return 0;
}
