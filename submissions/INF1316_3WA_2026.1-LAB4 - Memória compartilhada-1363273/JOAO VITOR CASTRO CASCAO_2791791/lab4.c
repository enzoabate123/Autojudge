#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <string.h>

#define NUM_WORKERS 10

/* Operações de semáforo */
void sem_wait_op(int semid, int semnum) {
    struct sembuf op = {semnum, -1, 0};
    semop(semid, &op, 1);
}
void sem_signal_op(int semid, int semnum) {
    struct sembuf op = {semnum, 1, 0};
    semop(semid, &op, 1);
}

void run_scenario(int N) {
    printf(" CENÁRIO: vetor com %d posições\n", N);

    /* memória compartilhada*/
    int shmid = shmget(IPC_PRIVATE, N * sizeof(int), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); exit(1); }
    int *vetor = (int *) shmat(shmid, NULL, 0);
    if (vetor == (int *)-1) { perror("shmat"); exit(1); }

    /* semáforo de largada (barreira) */
    /* sem 0 = gate (começa fechado = 0, pai abre para NUM_WORKERS) */
    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget"); exit(1); }
    semctl(semid, 0, SETVAL, 0);   /* fechado */

    /* Inicializa vetor com 1 */
    for (int i = 0; i < N; i++) vetor[i] = 1;
    printf("Vetor inicializado com 1 em todas as %d posições.\n", N);
    printf("Criando %d processos filhos...\n", NUM_WORKERS);

    /* Cria todos os filhos ANTES de liberar a barreira */
    for (int w = 0; w < NUM_WORKERS; w++) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(1); }
        if (pid == 0) {
            /* FILHO: espera o sinal de largada */
            sem_wait_op(semid, 0);

            /* Opera em TODAS as posições sem qualquer sincronização */
            for (int i = 0; i < N; i++) {
                int val = vetor[i];     /* lê  */
                val = val * 2 + 2;     /* opera */
                vetor[i] = val;        /* escreve — race condition */
            }

            shmdt(vetor);
            _exit(0);   /* _exit: não herda mais nada do pai */
        }
        /* PAI: continua para criar o próximo filho */
    }

    /* Libera a barreira de uma vez para todos os filhos */
    struct sembuf open_gate = {0, NUM_WORKERS, 0};
    semop(semid, &open_gate, 1);
    printf("Barreira liberada — %d processos operando simultaneamente.\n", NUM_WORKERS);

    /* Pai espera todos os filhos */
    for (int w = 0; w < NUM_WORKERS; w++) wait(NULL);

    /* Calcula valor esperado: f(x)=2x+2 aplicado 10 vezes a 1
       f^n(x) = 2^n * x + 2*(2^n - 1) */
    long long esperado = 1;
    for (int k = 0; k < NUM_WORKERS; k++) esperado = 2*esperado + 2;

    /* Verifica */
    int primeiro = vetor[0];
    int divergencias = 0;
    int min_val = vetor[0], max_val = vetor[0];

    for (int i = 0; i < N; i++) {
        if (vetor[i] != primeiro) divergencias++;
        if (vetor[i] < min_val) min_val = vetor[i];
        if (vetor[i] > max_val) max_val = vetor[i];
    }

    printf("\n--- RESULTADO ---\n");
    printf("Valor esperado (f aplicada 10x sobre 1): %lld\n", esperado);
    printf("Valor mínimo encontrado no vetor:        %d\n", min_val);
    printf("Valor máximo encontrado no vetor:        %d\n", max_val);
    printf("Posições com valor =! vetor[0]:           %d / %d\n", divergencias, N);

    if (divergencias == 0 && min_val == (int)esperado)
        printf("Todos os valores são IGUAIS e CORRETOS (%d)\n", primeiro);
    else if (divergencias == 0)
        printf("Todos os valores são iguais entre si (%d), mas INCORRETOS (esperado %lld)\n",
               primeiro, esperado);
    else
        printf("Os valores não são todos iguais\n" "  %d posições com valores divergentes\n", divergencias);

    shmdt(vetor);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);
}

int main(void) {
    run_scenario(10000);
    run_scenario(100000);
    return 0;
}