/* lab7_threads.c
 * Lab 7 – Paralelismo e Concorrência (versão threads)
 *
 * Uso: ./lab7_threads [NUM_WORKERS]   (padrão: 10)
 *
 * Vetor de 10.000 inteiros inicializados com 5.
 * NUM_WORKERS threads, cada uma aplica
 *   v[i] = v[i] * 2 + 2  em TODAS as posições (sem sincronização).
 *
 * Timing: gettimeofday — não conta criação nem término das threads.
 * Mecanismo de exclusão do tempo de criação: flag volatile 'pode_comecar'.
 *
 * Compilar:
 *   gcc -Wall -o lab7_threads lab7_threads.c -pthread
 *
 * INF1316 – Sistemas Operacionais 2026.1
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define VETOR_SIZE 10000

static int vetor[VETOR_SIZE];
static volatile int pode_comecar = 0;
static int num_workers_global;

/* ------------------------------------------------------------------ */
static void *trabalho(void *arg)
{
    int i;
    while (!pode_comecar)
        ;
    for (i = 0; i < VETOR_SIZE; i++)
        vetor[i] = vetor[i] * 2 + 2;
    return NULL;
}

/* ------------------------------------------------------------------ */
int main(int argc, char *argv[])
{
    int num_workers = (argc > 1) ? atoi(argv[1]) : 10;
    pthread_t *tids;
    struct timeval t_inicio, t_fim;
    long elapsed_us;
    int i;
    int iguais, val0, vmin, vmax;

    if (num_workers <= 0) { fprintf(stderr, "NUM_WORKERS deve ser > 0\n"); exit(1); }

    num_workers_global = num_workers;

    tids = malloc(num_workers * sizeof(pthread_t));
    if (!tids) { perror("malloc"); exit(1); }

    /* --- Reinicia flag e vetor --- */
    pode_comecar = 0;
    for (i = 0; i < VETOR_SIZE; i++)
        vetor[i] = 5;

    /* --- Cria todas as threads (ficam em busy-wait) --- */
    for (i = 0; i < num_workers; i++) {
        if (pthread_create(&tids[i], NULL, trabalho, NULL) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    /* --- INÍCIO da medição: registra tempo e libera as threads --- */
    gettimeofday(&t_inicio, NULL);
    pode_comecar = 1;

    /* --- Aguarda todas terminarem --- */
    for (i = 0; i < num_workers; i++)
        pthread_join(tids[i], NULL);

    /* --- FIM da medição --- */
    gettimeofday(&t_fim, NULL);

    elapsed_us = (t_fim.tv_sec  - t_inicio.tv_sec)  * 1000000L
               + (t_fim.tv_usec - t_inicio.tv_usec);

    /* --- Verificação: todas as posições iguais? --- */
    val0  = vetor[0];
    vmin  = vetor[0];
    vmax  = vetor[0];
    iguais = 1;
    for (i = 1; i < VETOR_SIZE; i++) {
        if (vetor[i] != val0) iguais = 0;
        if (vetor[i] < vmin)  vmin = vetor[i];
        if (vetor[i] > vmax)  vmax = vetor[i];
    }

    long esperado = 5;
    for (i = 0; i < num_workers; i++)
        esperado = esperado * 2 + 2;

    /* --- Resultados (formato CSV-friendly para o script) --- */
    printf("[threads]   NUM_WORKERS=%-3d  tempo=%ld us (%.3f ms)  "
           "iguais=%s  min=%d  max=%d  esperado=%ld\n",
           num_workers, elapsed_us, elapsed_us / 1000.0,
           iguais ? "SIM" : "NAO", vmin, vmax, esperado);

    free(tids);
    return 0;
}
