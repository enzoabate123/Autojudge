#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define N               10000
#define DEFAULT_WORKERS 10

static int v[N];
static pthread_barrier_t barrier;

static void *worker(void *arg)
{
    (void)arg;

    pthread_barrier_wait(&barrier);

    for (int i = 0; i < N; i++)
        v[i] = v[i] * 2 + 2;

    return NULL;
}

int main(int argc, char *argv[])
{
    int W = (argc > 1) ? atoi(argv[1]) : DEFAULT_WORKERS;
    if (W <= 0 || W > 1024) { fprintf(stderr, "workers invalido\n"); return 1; }

    for (int i = 0; i < N; i++) v[i] = 5;

    pthread_barrier_init(&barrier, NULL, (unsigned)(W + 1));

    pthread_t *tids = malloc(W * sizeof(pthread_t));
    if (!tids) { perror("malloc"); return 1; }

    for (int w = 0; w < W; w++) {
        if (pthread_create(&tids[w], NULL, worker, NULL) != 0) {
            perror("pthread_create"); exit(1);
        }
    }

    pthread_barrier_wait(&barrier);

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);

    for (int w = 0; w < W; w++)
        pthread_join(tids[w], NULL);

    gettimeofday(&t2, NULL);

    long us = (t2.tv_sec  - t1.tv_sec)  * 1000000L
            + (t2.tv_usec - t1.tv_usec);

    int ok = 1;
    int vmin = v[0], vmax = v[0];
    long long soma = 0;
    int diff_count = 0;

    for (int i = 0; i < N; i++) {
        soma += v[i];
        if (v[i] < vmin) vmin = v[i];
        if (v[i] > vmax) vmax = v[i];
        if (v[i] != v[0]) { ok = 0; diff_count++; }
    }

    printf("=== THREADS (W=%d) ===\n", W);
    printf("Tempo de execucao    : %ld us (%.3f ms)\n", us, us / 1000.0);
    printf("Todas posicoes iguais: %s\n", ok ? "SIM" : "NAO");
    printf("v[0]=%d  min=%d  max=%d  media=%.2f  posicoes_divergentes=%d\n",
           v[0], vmin, vmax, (double)soma / N, diff_count);

    printf("\nValores esperados por numero de aplicacoes (f(x)=2x+2, x0=5):\n");
    int x = 5;
    for (int k = 0; k <= W && k <= 10; k++) {
        printf("  k=%2d -> %d\n", k, x);
        if (k < W) x = x * 2 + 2;
    }

    printf("\nExplicacao:\n"
           "  Threads compartilham o mesmo espaco de enderecamento.\n"
           "  A operacao v[i]=v[i]*2+2 envolve 3 passos nao-atomicos:\n"
           "    1) leitura de v[i]\n"
           "    2) calculo do novo valor\n"
           "    3) escrita em v[i]\n"
           "  Se duas threads executam passos intercalados (data race),\n"
           "  o resultado e imprevisivel: algumas posicoes podem ter\n"
           "  o resultado de 1 operacao, outras de 2, outras de mais.\n"
           "  Corrida de dados => comportamento indefinido em C!\n");

    pthread_barrier_destroy(&barrier);
    free(tids);
    return 0;
}
