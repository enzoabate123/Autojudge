#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

#ifndef TAM_VETOR
#define TAM_VETOR 10000
#endif

#define NUM_PROCESSOS 10

int main() {
    int segmento, status;
    int *vetor;
    pid_t pids[NUM_PROCESSOS];

    printf("=== Teste com vetor de %d posicoes ===\n\n", TAM_VETOR);

    segmento = shmget(IPC_PRIVATE, TAM_VETOR * sizeof(int),
                       IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (segmento == -1) {
        perror("Erro ao alocar memoria compartilhada");
        exit(-1);
    }

    vetor = (int *) shmat(segmento, 0, 0);
    if (vetor == (int *) -1) {
        perror("Erro ao anexar memoria compartilhada");
        exit(-1);
    }

    for (int i = 0; i < TAM_VETOR; i++)
        vetor[i] = 1;

    for (int p = 0; p < NUM_PROCESSOS; p++) {
        pids[p] = fork();
        if (pids[p] < 0) {
            perror("Erro ao criar processo filho");
            exit(-1);
        }
        if (pids[p] == 0) {
            for (int i = 0; i < TAM_VETOR; i++)
                vetor[i] = vetor[i] * 2 + 2;
            printf("Trabalhador %d (pid=%d) terminou.\n", p + 1, getpid());
            shmdt(vetor);
            exit(0);
        }
    }

    for (int i = 0; i < NUM_PROCESSOS; i++)
        wait(&status);

    printf("\nTodos os trabalhadores terminaram.\n\n");

    int primeiro_valor = vetor[0];
    int todos_iguais = 1;
    int diferentes = 0;
    int valor_min = vetor[0], valor_max = vetor[0];

    for (int i = 0; i < TAM_VETOR; i++) {
        if (vetor[i] != primeiro_valor) {
            todos_iguais = 0;
            diferentes++;
        }
        if (vetor[i] < valor_min) valor_min = vetor[i];
        if (vetor[i] > valor_max) valor_max = vetor[i];
    }

    long long esperado = 1;
    for (int i = 0; i < NUM_PROCESSOS; i++)
        esperado = esperado * 2 + 2;

    printf("Valor esperado (sequencial): %lld\n", esperado);
    printf("Primeiras 10 posicoes: ");
    for (int i = 0; i < 10 && i < TAM_VETOR; i++)
        printf("%d ", vetor[i]);
    printf("\nUltimas 10 posicoes:   ");
    for (int i = (TAM_VETOR > 10 ? TAM_VETOR - 10 : 0); i < TAM_VETOR; i++)
        printf("%d ", vetor[i]);

    printf("\n\nValor minimo: %d\n", valor_min);
    printf("Valor maximo: %d\n", valor_max);

    if (todos_iguais)
        printf("\nTODAS as posicoes tem o MESMO valor: %d\n", primeiro_valor);
    else
        printf("\nAs posicoes NAO sao todas iguais! Diferentes: %d de %d\n", diferentes, TAM_VETOR);

    shmdt(vetor);
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}
