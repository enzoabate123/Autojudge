/* lab7_processos.c
 * Lab 7 – Paralelismo e Concorrência (versão processos)
 *
 * Uso: ./lab7_processos [NUM_WORKERS]   (padrão: 10)
 *
 * Vetor de 10.000 inteiros inicializados com 5.
 * NUM_WORKERS processos irmãos, cada um aplica
 *   v[i] = v[i] * 2 + 2  em TODAS as posições (sem sincronização).
 *
 * Timing: gettimeofday — não conta criação nem término dos processos.
 * Mecanismo de exclusão do tempo de fork: SIGSTOP/SIGCONT.
 *
 * Compilar:
 *   gcc -Wall -o lab7_processos lab7_processos.c
 *
 * INF1316 – Sistemas Operacionais 2026.1
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <sys/time.h>

#define VETOR_SIZE 10000

/* ------------------------------------------------------------------ */
static void trabalho(int *vetor)
{
    int i;
    for (i = 0; i < VETOR_SIZE; i++)
        vetor[i] = vetor[i] * 2 + 2;
}

/* ------------------------------------------------------------------ */
int main(int argc, char *argv[])
{
    int num_workers = (argc > 1) ? atoi(argv[1]) : 10;
    pid_t *pids;
    struct timeval t_inicio, t_fim;
    long elapsed_us;
    int shmid, i;
    int *vetor;
    int iguais, val0, vmin, vmax;

    if (num_workers <= 0) { fprintf(stderr, "NUM_WORKERS deve ser > 0\n"); exit(1); }

    pids = malloc(num_workers * sizeof(pid_t));
    if (!pids) { perror("malloc"); exit(1); }

    /* --- Cria segmento de memória compartilhada --- */
    shmid = shmget(IPC_PRIVATE,
                   VETOR_SIZE * sizeof(int),
                   IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (shmid < 0) { perror("shmget"); exit(1); }

    vetor = (int *) shmat(shmid, 0, 0);
    if (vetor == (int *)-1) { perror("shmat"); exit(1); }

    /* --- Inicializa vetor --- */
    for (i = 0; i < VETOR_SIZE; i++)
        vetor[i] = 5;

    /* --- Cria trabalhadores e os para imediatamente (SIGSTOP) --- */
    for (i = 0; i < num_workers; i++) {
        pids[i] = fork();
        if (pids[i] < 0) { perror("fork"); exit(1); }

        if (pids[i] == 0) {
            /* ---- FILHO ---- */
            trabalho(vetor);
            shmdt(vetor);
            exit(0);
        }

        kill(pids[i], SIGSTOP);
    }

    /* --- INÍCIO da medição de tempo --- */
    gettimeofday(&t_inicio, NULL);

    /* --- Libera todos os trabalhadores de uma vez --- */
    for (i = 0; i < num_workers; i++)
        kill(pids[i], SIGCONT);

    /* --- Aguarda todos terminarem --- */
    for (i = 0; i < num_workers; i++)
        waitpid(pids[i], NULL, 0);

    /* --- FIM da medição de tempo --- */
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
    printf("[processos] NUM_WORKERS=%-3d  tempo=%ld us (%.3f ms)  "
           "iguais=%s  min=%d  max=%d  esperado=%ld\n",
           num_workers, elapsed_us, elapsed_us / 1000.0,
           iguais ? "SIM" : "NAO", vmin, vmax, esperado);

    shmdt(vetor);
    shmctl(shmid, IPC_RMID, 0);
    free(pids);

    return 0;
}
