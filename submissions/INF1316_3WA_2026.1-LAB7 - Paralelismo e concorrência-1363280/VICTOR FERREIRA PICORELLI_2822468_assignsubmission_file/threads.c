#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TAM 10000
#define N 10

int v[TAM];

void *trabalhador(void *arg)
{
    int i;
    struct timeval inicio, fim;

    gettimeofday(&inicio, NULL);

    for (i = 0; i < TAM; i++)
    {
        v[i] = v[i] * 2 + 2;
    }

    gettimeofday(&fim, NULL);

    long tempo = (fim.tv_sec - inicio.tv_sec) * 1000000L +
                 (fim.tv_usec - inicio.tv_usec);

    printf("Thread terminou em %ld us\n", tempo);

    return NULL;
}

int main()
{
    int i;

    for (i = 0; i < TAM; i++)
    {
        v[i] = 5;
    }

    pthread_t threads[N];

    for (i = 0; i < N; i++)
    {
        pthread_create(&threads[i], NULL, trabalhador, NULL);
    }

    for (i = 0; i < N; i++)
    {
        pthread_join(threads[i], NULL);
    }

    int iguais = 1;
    for (i = 1; i < TAM; i++)
    {
        if (v[i] != v[0])
        {
            iguais = 0;
            break;
        }
    }

    printf("\nValor final no vetor: %d\n", v[0]);
    printf("Todas as posicoes iguais? %s\n", iguais ? "SIM" : "NAO");

    return 0;
}