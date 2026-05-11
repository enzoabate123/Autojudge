#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <string.h>

#define TAM 10000
#define VALOR_INICIAL 5
#define DEFAULT_WORKERS 10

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

int main(int argc, char *argv[])
{
    int workers = DEFAULT_WORKERS;
    if (argc > 1)
    {
        workers = atoi(argv[1]);
        if (workers <= 0)
        {
            fprintf(stderr, "Número de processos inválido.\n");
            return 1;
        }
    }

    int *vetor = mmap(NULL, TAM * sizeof(int),
                      PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_ANONYMOUS,
                      -1, 0);

    if (vetor == MAP_FAILED)
    {
        perror("mmap vetor");
        return 1;
    }

    for (int i = 0; i < TAM; i++)
    {
        vetor[i] = VALOR_INICIAL;
    }

    int start_pipe[2];
    if (pipe(start_pipe) == -1)
    {
        perror("pipe start");
        return 1;
    }

    int (*done_pipes)[2] = malloc(workers * sizeof(int[2]));
    pid_t *pids = malloc(workers * sizeof(pid_t));
    if (!done_pipes || !pids)
    {
        perror("malloc");
        return 1;
    }

    for (int i = 0; i < workers; i++)
    {
        if (pipe(done_pipes[i]) == -1)
        {
            perror("pipe done");
            return 1;
        }
    }

    for (int w = 0; w < workers; w++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork");
            return 1;
        }

        if (pid == 0)
        {
            close(start_pipe[1]);

            for (int j = 0; j < workers; j++)
            {
                close(done_pipes[j][0]);
                if (j != w)
                    close(done_pipes[j][1]);
            }

            char c;
            if (read(start_pipe[0], &c, 1) != 1)
            {
                perror("read start");
                exit(1);
            }
            close(start_pipe[0]);

            for (int i = 0; i < TAM; i++)
            {
                vetor[i] = vetor[i] * 2 + 2;
            }

            if (write(done_pipes[w][1], "X", 1) != 1)
            {
                perror("write done");
                exit(1);
            }

            close(done_pipes[w][1]);
            munmap(vetor, TAM * sizeof(int));
            exit(0);
        }
        else
        {
            pids[w] = pid;
        }
    }

    close(start_pipe[0]);
    for (int i = 0; i < workers; i++)
    {
        close(done_pipes[i][1]); // pai só lê done
    }

    struct timeval inicio, fim;

    gettimeofday(&inicio, NULL);

    for (int i = 0; i < workers; i++)
    {
        if (write(start_pipe[1], "S", 1) != 1)
        {
            perror("write start");
            return 1;
        }
    }
    close(start_pipe[1]);

    for (int i = 0; i < workers; i++)
    {
        char c;
        if (read(done_pipes[i][0], &c, 1) != 1)
        {
            perror("read done");
            return 1;
        }
        close(done_pipes[i][0]);
    }

    gettimeofday(&fim, NULL);

    for (int i = 0; i < workers; i++)
    {
        waitpid(pids[i], NULL, 0);
    }

    int esperado = valor_esperado(VALOR_INICIAL, workers);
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

    printf("=== PROCESSOS ===\n");
    printf("Quantidade de processos: %d\n", workers);
    printf("Tempo de execução (sem criação/termino): %.3f ms\n", diferenca_ms(inicio, fim));
    printf("Valor esperado por posição: %d\n", esperado);
    printf("Primeiro valor encontrado: %d\n", primeiro);
    printf("Todas as posições são iguais? %s\n", todos_iguais ? "SIM" : "NAO");
    printf("Todas as posições estão no valor esperado? %s\n", todos_esperados ? "SIM" : "NAO");

    if (!todos_iguais || !todos_esperados)
    {
        printf("Conclusão: houve condição de corrida entre processos sobre a memória compartilhada.\n");
    }
    else
    {
        printf("Conclusão: nesta execução específica, o resultado coincidiu com o esperado.\n");
    }

    munmap(vetor, TAM * sizeof(int));
    free(done_pipes);
    free(pids);

    return 0;
}