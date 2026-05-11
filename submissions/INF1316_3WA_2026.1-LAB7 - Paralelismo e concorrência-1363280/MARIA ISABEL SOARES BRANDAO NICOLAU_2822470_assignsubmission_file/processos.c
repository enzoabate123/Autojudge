/*
 *
 * Cria um vetor de TAMANHO inteiros (iniciados com 5) em memoria
 * compartilhada (mmap MAP_SHARED) e dispara NUM_TRABALHADORES processos
 * filhos (irmaos entre si).  Cada processo executa:
 *   vetor[i] = vetor[i] * 2 + 2   para todos i
 * sem nenhuma sincronizacao.
 *
 * Objetivo: observar a condicao de corrida e medir o tempo de execucao.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <unistd.h>

#define TAMANHO           10000
#define NUM_TRABALHADORES 10

/*
 * Valor esperado se os trabalhadores rodassem sequencialmente:
 *   v_n = (v_0 + 2) * 2^n - 2   com v_0 = 5, n = NUM_TRABALHADORES
 *   v_10 = 7 * 1024 - 2 = 7166
 */
#define ESPERADO  (7 * (1 << NUM_TRABALHADORES) - 2)

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int *criar_vetor_compartilhado(int n) {
    int *v = mmap(NULL, (size_t)n * sizeof(int),
                  PROT_READ | PROT_WRITE,
                  MAP_ANON | MAP_SHARED, -1, 0);
    if (v == MAP_FAILED) { perror("mmap"); exit(1); }
    return v;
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

int main(void) {
    printf("Vetor: %d posicoes, valor inicial = 5\n", TAMANHO);
    printf("Trabalhadores: %d processos filhos (irmaos)\n\n", NUM_TRABALHADORES);

    int *vetor = criar_vetor_compartilhado(TAMANHO);
    inicializar_vetor(vetor, TAMANHO, 5);

    pid_t pids[NUM_TRABALHADORES];

    /* --- criacao dos processos (nao contada no tempo) --- */
    printf("Criando processos trabalhadores...\n");
    for (int w = 0; w < NUM_TRABALHADORES; w++) {
        pids[w] = fork();
        if (pids[w] < 0) { perror("fork"); exit(1); }
        if (pids[w] == 0) {
            /* cada processo faz vetor[i] = vetor[i]*2+2 em todas as posicoes */
            for (int i = 0; i < TAMANHO; i++)
                vetor[i] = vetor[i] * 2 + 2;
            _exit(0);
        }
    }

    /* --- inicio da medicao: apos criar todos os processos --- */
    struct timeval inicio, fim;
    gettimeofday(&inicio, NULL);

    for (int w = 0; w < NUM_TRABALHADORES; w++)
        waitpid(pids[w], NULL, 0);

    /* --- fim da medicao: apos todos os processos terminarem --- */
    gettimeofday(&fim, NULL);

    long delta = (fim.tv_sec  - inicio.tv_sec)  * 1000000L
               + (fim.tv_usec - inicio.tv_usec);
    printf("Tempo de execucao: %ld us  (%.3f ms)\n", delta, delta / 1000.0);

    verificar_vetor(vetor, TAMANHO, ESPERADO);

    munmap(vetor, (size_t)TAMANHO * sizeof(int));
    return 0;
}
