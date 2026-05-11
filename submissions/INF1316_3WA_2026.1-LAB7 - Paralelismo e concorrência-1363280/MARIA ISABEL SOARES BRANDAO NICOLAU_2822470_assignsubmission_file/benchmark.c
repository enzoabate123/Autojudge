/*

 * Mede o tempo de execucao para N = {1,2,4,8,10,16,20} trabalhadores
 * usando processos e threads, imprimindo uma tabela comparativa.
 *
 * Objetivo: explorar como a eficiencia varia com o numero de workers.

 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>

#define TAMANHO 10000

typedef struct {
    int *vetor;
    int  tamanho;
} Args;

/* operacao comum a processos e threads */
static void trabalho(int *v, int n) {
    for (int i = 0; i < n; i++)
        v[i] = v[i] * 2 + 2;
}

static void *trabalhador_thread(void *arg) {
    Args *a = (Args *)arg;
    trabalho(a->vetor, a->tamanho);
    pthread_exit(NULL);
}

/* 
 * Aloca vetor compartilhado (mmap), cria num_trab filhos,
 * mede o tempo de execucao e retorna em microsegundos.        */
long medir_processos(int num_trab) {
    int *v = mmap(NULL, (size_t)TAMANHO * sizeof(int),
                  PROT_READ | PROT_WRITE, MAP_ANON | MAP_SHARED, -1, 0);
    if (v == MAP_FAILED) { perror("mmap"); exit(1); }
    for (int i = 0; i < TAMANHO; i++) v[i] = 5;

    pid_t *pids = malloc((size_t)num_trab * sizeof(pid_t));
    for (int w = 0; w < num_trab; w++) {
        pids[w] = fork();
        if (pids[w] < 0) { perror("fork"); exit(1); }
        if (pids[w] == 0) { trabalho(v, TAMANHO); _exit(0); }
    }

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);              /* inicio: apos todos os forks */
    for (int w = 0; w < num_trab; w++) waitpid(pids[w], NULL, 0);
    gettimeofday(&t2, NULL);              /* fim: apos todos terminarem */

    free(pids);
    munmap(v, (size_t)TAMANHO * sizeof(int));
    return (t2.tv_sec - t1.tv_sec) * 1000000L + (t2.tv_usec - t1.tv_usec);
}

/* 
 * Aloca vetor no heap, cria num_trab threads,
 * mede o tempo de execucao e retorna em microsegundos.        */
long medir_threads(int num_trab) {
    int *v = malloc((size_t)TAMANHO * sizeof(int));
    for (int i = 0; i < TAMANHO; i++) v[i] = 5;

    pthread_t *tids = malloc((size_t)num_trab * sizeof(pthread_t));
    Args      *args = malloc((size_t)num_trab * sizeof(Args));

    for (int t = 0; t < num_trab; t++) {
        args[t].vetor   = v;
        args[t].tamanho = TAMANHO;
        if (pthread_create(&tids[t], NULL, trabalhador_thread, &args[t]) != 0) {
            perror("pthread_create"); exit(1);
        }
    }

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);              /* inicio: apos todos os creates */
    for (int t = 0; t < num_trab; t++) pthread_join(tids[t], NULL);
    gettimeofday(&t2, NULL);              /* fim: apos todos terminarem */

    free(args); free(tids); free(v);
    return (t2.tv_sec - t1.tv_sec) * 1000000L + (t2.tv_usec - t1.tv_usec);
}

int main(void) {
    int contagens[] = {1, 2, 4, 8, 10, 16, 20};
    int n_testes = (int)(sizeof(contagens) / sizeof(contagens[0]));

    printf("Vetor: %d inteiros | Operacao: v[i]=v[i]*2+2 (sem sincronizacao)\n\n", TAMANHO);

    printf("%-14s | %-15s | %-13s | %s\n",
           "Trabalhadores", "Processos (us)", "Threads (us)", "Razao P/T");
    printf("%-14s-+-%-15s-+-%-13s-+-%s\n",
           "--------------", "---------------", "-------------", "---------");

    for (int i = 0; i < n_testes; i++) {
        int  n  = contagens[i];
        long tp = medir_processos(n);
        long tt = medir_threads(n);
        double razao = (tt > 0) ? (double)tp / tt : 0.0;
        printf("%-14d | %-15ld | %-13ld | %.2f\n", n, tp, tt, razao);
    }

    printf("\n");
    return 0;
}
