/*

 *
 * Mesma logica do programa com processos, mas usando threads POSIX.
 * Threads compartilham o espaco de enderecamento do processo pai,
 * portanto o vetor pode ser uma variavel global — sem necessidade de mmap.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>

#define TAMANHO           10000
#define NUM_TRABALHADORES 10

/*
 * Valor esperado se os trabalhadores rodassem sequencialmente:
 *   v_n = (v_0 + 2) * 2^n - 2   com v_0 = 5, n = NUM_TRABALHADORES
 *   v_10 = 7 * 1024 - 2 = 7166
 */
#define ESPERADO  (7 * (1 << NUM_TRABALHADORES) - 2)

/* vetor compartilhado entre todas as threads (dados globais do processo) */
static int vetor[TAMANHO];

typedef struct {
    int *vetor;
    int  tamanho;
} ArgsTrabalhador;

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

void inicializar_vetor(int *v, int n, int valor) {
    for (int i = 0; i < n; i++) v[i] = valor;
}

void verificar_vetor(int *v, int n, int esperado) {
    int min_val = v[0], max_val = v[0];
    int corretos = 0, todos_iguais = 1;
    int primeiro = v[0];

    for (int i = 0; i < n; i++) {
        if (v[i] < min_val) min_val = v[i];
        if (v[i] > max_val) max_val = v[i];
        if (v[i] == esperado) corretos++;
        if (v[i] != primeiro) todos_iguais = 0;
    }

    /* conta valores distintos via copia ordenada */
    int *copia = malloc((size_t)n * sizeof(int));
    memcpy(copia, v, (size_t)n * sizeof(int));
    qsort(copia, (size_t)n, sizeof(int), comparar_int);
    int distintos = 1;
    for (int i = 1; i < n; i++)
        if (copia[i] != copia[i-1]) distintos++;
    free(copia);

    printf("\n--- Verificacao do vetor ---\n");
    printf("  Valor inicial           : 5\n");
    printf("  Esperado (sem corrida)  : %d\n", esperado);
    printf("  Valor minimo encontrado : %d\n", min_val);
    printf("  Valor maximo encontrado : %d\n", max_val);
    printf("  Posicoes com valor certo: %d / %d  (%.1f%%)\n",
           corretos, n, 100.0 * corretos / n);
    printf("  Valores distintos       : %d\n", distintos);

    if (todos_iguais)
        printf("  RESULTADO: PASSOU - todas as posicoes sao iguais (%d)\n", primeiro);
    else
        printf("  RESULTADO: FALHOU - condicao de corrida detectada!\n");
}

void *trabalhador_thread(void *arg) {
    ArgsTrabalhador *a = (ArgsTrabalhador *)arg;
    for (int i = 0; i < a->tamanho; i++)
        a->vetor[i] = a->vetor[i] * 2 + 2;
    pthread_exit(NULL);
}

int main(void) {
    printf("Vetor: %d posicoes, valor inicial = 5\n", TAMANHO);
    printf("Trabalhadores: %d threads\n\n", NUM_TRABALHADORES);

    inicializar_vetor(vetor, TAMANHO, 5);

    pthread_t       tids[NUM_TRABALHADORES];
    ArgsTrabalhador args[NUM_TRABALHADORES];

    /* --- criacao das threads (nao contada no tempo) --- */
    printf("Criando threads trabalhadoras...\n");
    for (int t = 0; t < NUM_TRABALHADORES; t++) {
        args[t].vetor   = vetor;
        args[t].tamanho = TAMANHO;
        if (pthread_create(&tids[t], NULL, trabalhador_thread, &args[t]) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    /* --- inicio da medicao: apos criar todas as threads --- */
    struct timeval inicio, fim;
    gettimeofday(&inicio, NULL);

    for (int t = 0; t < NUM_TRABALHADORES; t++)
        pthread_join(tids[t], NULL);

    /* --- fim da medicao: apos todas as threads terminarem --- */
    gettimeofday(&fim, NULL);

    long delta = (fim.tv_sec  - inicio.tv_sec)  * 1000000L
               + (fim.tv_usec - inicio.tv_usec);
    printf("Tempo de execucao: %ld us  (%.3f ms)\n", delta, delta / 1000.0);

    verificar_vetor(vetor, TAMANHO, ESPERADO);

    return 0;
}
