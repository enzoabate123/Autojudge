#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/mman.h>

#define N               10000
#define DEFAULT_WORKERS 10

static int v[N];

int main(int argc, char *argv[])
{
    int W = (argc > 1) ? atoi(argv[1]) : DEFAULT_WORKERS;
    if (W <= 0 || W > 1024) { fprintf(stderr, "workers invalido\n"); return 1; }

    for (int i = 0; i < N; i++) v[i] = 5;

    volatile int *go = mmap(NULL, sizeof(int),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (go == MAP_FAILED) { perror("mmap"); return 1; }
    *go = 0;

    pid_t *pids = malloc(W * sizeof(pid_t));
    if (!pids) { perror("malloc"); return 1; }

    for (int w = 0; w < W; w++) {
        pids[w] = fork();
        if (pids[w] < 0) { perror("fork"); exit(1); }

        if (pids[w] == 0) {
            while (!*go) usleep(10);

            for (int i = 0; i < N; i++)
                v[i] = v[i] * 2 + 2;

            exit(0);
        }
    }

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);
    *go = 1;

    for (int w = 0; w < W; w++)
        waitpid(pids[w], NULL, 0);

    gettimeofday(&t2, NULL);

    long us = (t2.tv_sec  - t1.tv_sec)  * 1000000L
            + (t2.tv_usec - t1.tv_usec);

    int ok = 1;
    for (int i = 1; i < N; i++)
        if (v[i] != v[0]) { ok = 0; break; }

    printf("=== PROCESSOS (W=%d) ===\n", W);
    printf("Tempo de execucao : %ld us (%.3f ms)\n", us, us / 1000.0);
    printf("Todas posicoes iguais: %s\n", ok ? "SIM" : "NAO");
    printf("Valor v[0] no pai : %d\n", v[0]);
    printf("\nExplicacao:\n"
           "  fork() duplica o espaco de enderecamento (copy-on-write).\n"
           "  Cada filho trabalha em sua PROPRIA copia do vetor.\n"
           "  O pai continua enxergando v[i]=5 porque nenhum filho\n"
           "  escreveu no endereco fisico do pai.\n"
           "  Nao ha corrida de dados: cada filho tem acesso exclusivo\n"
           "  ao seu espaco de memoria.\n");

    munmap((void *)go, sizeof(int));
    free(pids);
    return 0;
}
