#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>

#define TAM 10000
#define N 10

int main()
{
    int v[TAM];
    int i, j;

    for (i = 0; i < TAM; i++)
    {
        v[i] = 5;
    }

    pid_t pids[N];

    for (i = 0; i < N; i++)
    {
        pids[i] = fork();

        if (pids[i] == 0)
        {
            struct timeval inicio, fim;
            gettimeofday(&inicio, NULL);

            for (j = 0; j < TAM; j++)
            {
                v[j] = v[j] * 2 + 2;
            }

            gettimeofday(&fim, NULL);

            long tempo = (fim.tv_sec - inicio.tv_sec) * 1000000L +
                         (fim.tv_usec - inicio.tv_usec);

            printf("Processo %d terminou em %ld us\n", i, tempo);
            exit(0);
        }
    }

    for (i = 0; i < N; i++)
    {
        wait(NULL);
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

    printf("\nValor final no vetor do pai: %d\n", v[0]);
    printf("Todas as posicoes iguais? %s\n", iguais ? "SIM" : "NAO");

    return 0;
}