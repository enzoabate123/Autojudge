#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/time.h>

#define TAM 10000
#define VALOR_INICIAL 5

double diff_ms(struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 +
           (b.tv_usec - a.tv_usec) / 1000.0;
}

int main(int argc, char *argv[]) {
    int nproc = 10;
    if (argc > 1) nproc = atoi(argv[1]);
    if (nproc <= 0) {
        fprintf(stderr, "Numero de processos invalido.\n");
        return 1;
    }

    // vetor em memória compartilhada
    int *vet = mmap(NULL, TAM * sizeof(int),
                    PROT_READ | PROT_WRITE,
                    MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (vet == MAP_FAILED) {
        perror("mmap vetor");
        return 1;
    }

    for (int i = 0; i < TAM; i++) vet[i] = VALOR_INICIAL;

    // pipe para liberar início da execução
    int start_pipe[2];
    if (pipe(start_pipe) == -1) {
        perror("pipe start");
        return 1;
    }

    // pipe para sinalizar fim do trabalho
    int done_pipe[2];
    if (pipe(done_pipe) == -1) {
        perror("pipe done");
        return 1;
    }

    pid_t *pids = malloc(nproc * sizeof(pid_t));
    if (!pids) {
        perror("malloc");
        return 1;
    }

    for (int p = 0; p < nproc; p++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            close(start_pipe[1]);
            close(done_pipe[0]);

            char token;
            // espera o pai liberar a largada
            if (read(start_pipe[0], &token, 1) != 1) {
                perror("read start");
                _exit(1);
            }

            // trabalho: cada processo percorre TODO o vetor
            for (int i = 0; i < TAM; i++) {
                vet[i] = vet[i] * 2 + 2;
            }

            // avisa que terminou o trabalho
            token = 'X';
            if (write(done_pipe[1], &token, 1) != 1) {
                perror("write done");
                _exit(1);
            }

            _exit(0);
        }

        pids[p] = pid;
    }

    close(start_pipe[0]);
    close(done_pipe[1]);

    struct timeval t1, t2;

    // começa a medir só depois que todos já foram criados
    gettimeofday(&t1, NULL);

    // libera todos os processos
    for (int p = 0; p < nproc; p++) {
        char token = 'S';
        if (write(start_pipe[1], &token, 1) != 1) {
            perror("write start");
            return 1;
        }
    }

    // espera somente o fim do trabalho, sem contar wait()
    for (int p = 0; p < nproc; p++) {
        char token;
        if (read(done_pipe[0], &token, 1) != 1) {
            perror("read done");
            return 1;
        }
    }

    gettimeofday(&t2, NULL);

    // verificação automática
    int iguais = 1;
    int ref = vet[0];
    int min = vet[0], max = vet[0];

    for (int i = 1; i < TAM; i++) {
        if (vet[i] != ref) iguais = 0;
        if (vet[i] < min) min = vet[i];
        if (vet[i] > max) max = vet[i];
    }

    printf("=== PROCESSOS ===\n");
    printf("Numero de processos: %d\n", nproc);
    printf("Tempo de execucao (sem criacao/termino): %.3f ms\n", diff_ms(t1, t2));
    printf("Todas as posicoes iguais? %s\n", iguais ? "SIM" : "NAO");
    printf("Primeiro valor: %d\n", ref);
    printf("Minimo: %d | Maximo: %d\n", min, max);

    for (int p = 0; p < nproc; p++) {
        waitpid(pids[p], NULL, 0);
    }

    munmap(vet, TAM * sizeof(int));
    free(pids);
    return 0;
}