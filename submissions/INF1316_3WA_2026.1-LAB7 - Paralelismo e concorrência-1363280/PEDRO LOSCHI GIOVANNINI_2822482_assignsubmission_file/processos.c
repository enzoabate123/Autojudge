#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>

#define TAM 10000
#define DEFAULT_WORKERS 10

typedef struct {
    double tempo_ms;
} Resultado;

double diferenca_ms(struct timeval ini, struct timeval fim) {
    return (fim.tv_sec - ini.tv_sec) * 1000.0 +
           (fim.tv_usec - ini.tv_usec) / 1000.0;
}

int main(int argc, char *argv[]) {
    int nworkers = DEFAULT_WORKERS;

    if (argc > 1) {
        nworkers = atoi(argv[1]);
        if (nworkers <= 0) {
            printf("Numero de trabalhadores invalido.\n");
            return 1;
        }
    }

    int *vetor = malloc(TAM * sizeof(int));
    if (vetor == NULL) {
        printf("Erro ao alocar vetor.\n");
        return 1;
    }

    for (int i = 0; i < TAM; i++) {
        vetor[i] = 5;
    }

    int (*start_pipe)[2] = malloc(nworkers * sizeof(int[2]));
    int (*result_pipe)[2] = malloc(nworkers * sizeof(int[2]));
    pid_t *pids = malloc(nworkers * sizeof(pid_t));

    if (start_pipe == NULL || result_pipe == NULL || pids == NULL) {
        printf("Erro ao alocar estruturas auxiliares.\n");
        free(vetor);
        return 1;
    }

    for (int i = 0; i < nworkers; i++) {
        if (pipe(start_pipe[i]) < 0 || pipe(result_pipe[i]) < 0) {
            printf("Erro ao criar pipes.\n");
            free(vetor);
            free(start_pipe);
            free(result_pipe);
            free(pids);
            return 1;
        }
    }

    for (int i = 0; i < nworkers; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            printf("Erro no fork.\n");
            free(vetor);
            free(start_pipe);
            free(result_pipe);
            free(pids);
            return 1;
        }

        if (pids[i] == 0) {
            char sinal_inicio;
            Resultado r;
            struct timeval ini, fim;

            close(start_pipe[i][1]);
            close(result_pipe[i][0]);

            read(start_pipe[i][0], &sinal_inicio, 1);
            // O filho só começa a trabalhar quando o pai mandar iniciar.
            // Assim, o tempo de criação dos processos não entra na medição.

            gettimeofday(&ini, NULL);

            for (int j = 0; j < TAM; j++) {
                vetor[j] = vetor[j] * 2 + 2;
            }

            gettimeofday(&fim, NULL);

            r.tempo_ms = diferenca_ms(ini, fim);

            write(result_pipe[i][1], &r, sizeof(Resultado));

            close(start_pipe[i][0]);
            close(result_pipe[i][1]);

            free(vetor);
            free(start_pipe);
            free(result_pipe);
            free(pids);

            exit(0);
        }

        close(start_pipe[i][0]);
        close(result_pipe[i][1]);
    }

    for (int i = 0; i < nworkers; i++) {
        write(start_pipe[i][1], "S", 1);
        close(start_pipe[i][1]);
    }

    double maior_tempo = 0.0;
    double soma_tempos = 0.0;

    for (int i = 0; i < nworkers; i++) {
        Resultado r;
        read(result_pipe[i][0], &r, sizeof(Resultado));
        close(result_pipe[i][0]);

        soma_tempos += r.tempo_ms;
        if (r.tempo_ms > maior_tempo) {
            maior_tempo = r.tempo_ms;
        }
    }

    for (int i = 0; i < nworkers; i++) {
        waitpid(pids[i], NULL, 0);
    }

    int todos_iguais = 1;
    for (int i = 1; i < TAM; i++) {
        if (vetor[i] != vetor[0]) {
            todos_iguais = 0;
            break;
        }
    }

    printf("=== PROCESSOS ===\n");
    printf("Numero de processos trabalhadores: %d\n", nworkers);
    printf("Valor final em vetor[0]: %d\n", vetor[0]);
    printf("Todas as posicoes sao iguais? %s\n", todos_iguais ? "SIM" : "NAO");
    printf("Tempo maximo de trabalho (sem criacao/termino): %.3f ms\n", maior_tempo);
    printf("Tempo medio de trabalho: %.3f ms\n", soma_tempos / nworkers);

    free(vetor);
    free(start_pipe);
    free(result_pipe);
    free(pids);

    return 0;
}