#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define VALOR_INICIAL 5
#define DEFAULT_THREADS 10

int vetor[TAM];
int nthreads = DEFAULT_THREADS;

pthread_mutex_t start_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t start_cond = PTHREAD_COND_INITIALIZER;
int pode_comecar = 0;

pthread_mutex_t done_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t done_cond = PTHREAD_COND_INITIALIZER;
int concluidas = 0;

double diferenca_ms(struct timeval inicio, struct timeval fim)
{
    return (fim.tv_sec - inicio.tv_sec) * 1000.0 +
           (fim.tv_usec - inicio.tv_usec) / 1000.0;
}

int valor_esperado(int inicial, int repeticoes)
{
    int x = inicial;
    for (int i = 0; i < repeticoes; i++)
    {
        x = x * 2 + 2;
    }
    return x;
}

void *trabalhadora(void *arg)
{
    (void)arg;

    pthread_mutex_lock(&start_mutex);
    while (!pode_comecar)
    {
        pthread_cond_wait(&start_cond, &start_mutex);
    }
    pthread_mutex_unlock(&start_mutex);

    for (int i = 0; i < TAM; i++)
    {
        vetor[i] = vetor[i] * 2 + 2;
    }

    pthread_mutex_lock(&done_mutex);
    concluidas++;
    if (concluidas == nthreads)
    {
        pthread_cond_signal(&done_cond);
    }
    pthread_mutex_unlock(&done_mutex);

    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        nthreads = atoi(argv[1]);
        if (nthreads <= 0)
        {
            fprintf(stderr, "Número de threads inválido.\n");
            return 1;
        }
    }

    pthread_t *threads = malloc(nthreads * sizeof(pthread_t));
    if (!threads)
    {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < TAM; i++)
    {
        vetor[i] = VALOR_INICIAL;
    }

    for (int i = 0; i < nthreads; i++)
    {
        if (pthread_create(&threads[i], NULL, trabalhadora, NULL) != 0)
        {
            perror("pthread_create");
            free(threads);
            return 1;
        }
    }

    struct timeval inicio, fim;

    gettimeofday(&inicio, NULL);

    pthread_mutex_lock(&start_mutex);
    pode_comecar = 1;
    pthread_cond_broadcast(&start_cond);
    pthread_mutex_unlock(&start_mutex);

    pthread_mutex_lock(&done_mutex);
    while (concluidas < nthreads)
    {
        pthread_cond_wait(&done_cond, &done_mutex);
    }
    pthread_mutex_unlock(&done_mutex);

    gettimeofday(&fim, NULL);

    for (int i = 0; i < nthreads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    int esperado = valor_esperado(VALOR_INICIAL, nthreads);
    int todos_iguais = 1;
    int todos_esperados = 1;
    int primeiro = vetor[0];

    for (int i = 1; i < TAM; i++)
    {
        if (vetor[i] != primeiro)
        {
            todos_iguais = 0;
        }
    }

    for (int i = 0; i < TAM; i++)
    {
        if (vetor[i] != esperado)
        {
            todos_esperados = 0;
            break;
        }
    }

    printf("=== THREADS ===\n");
    printf("Quantidade de threads: %d\n", nthreads);
    printf("Tempo de execução (sem criação/termino): %.3f ms\n", diferenca_ms(inicio, fim));
    printf("Valor esperado por posição: %d\n", esperado);
    printf("Primeiro valor encontrado: %d\n", primeiro);
    printf("Todas as posições são iguais? %s\n", todos_iguais ? "SIM" : "NAO");
    printf("Todas as posições estão no valor esperado? %s\n", todos_esperados ? "SIM" : "NAO");

    if (!todos_iguais || !todos_esperados)
    {
        printf("Conclusão: houve condição de corrida entre threads.\n");
    }
    else
    {
        printf("Conclusão: nesta execução específica, o resultado coincidiu com o esperado.\n");
    }

    free(threads);
    return 0;
}