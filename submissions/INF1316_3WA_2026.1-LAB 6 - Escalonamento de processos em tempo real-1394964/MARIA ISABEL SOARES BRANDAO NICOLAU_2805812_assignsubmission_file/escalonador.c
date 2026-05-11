#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

/*
 * Escalonamento de processos de tempo real
 *
 * Timeline por minuto (tv_sec % 60):
 *   [ 0,  5) -> P3
 *   [ 5, 25) -> P1
 *   [25, 45) -> P3
 *   [45, 60) -> P2
 */

void processo_filho(int id) {
    while (1) {
        printf("P%d executando (PID=%d)\n", id, getpid());
        fflush(stdout);
        sleep(1);
    }
}

/* Retorna qual processo deve estar ativo (1, 2 ou 3) */
int processo_ativo(void) {
    struct timeval T;
    gettimeofday(&T, NULL);
    long sec = T.tv_sec % 60;

    if (sec >= 5 && sec < 25)
        return 1; /* P1: [5, 25) */
    if (sec >= 45)
        return 2; /* P2: [45, 60) */
    return 3;     /* P3: [0,5) e [25,45) */
}

int main(void) {
    pid_t pid[4]; /* índices 1..3 */

    /* Cria os três filhos e os para imediatamente */
    for (int i = 1; i <= 3; i++) {
        pid[i] = fork();
        if (pid[i] < 0) {
            perror("fork");
            exit(1);
        }
        if (pid[i] == 0) {
            processo_filho(i);
            exit(0); /* nunca alcançado */
        }
        kill(pid[i], SIGSTOP);
    }

    printf("Escalonador iniciado. PIDs: P1=%d P2=%d P3=%d\n",
           pid[1], pid[2], pid[3]);
    fflush(stdout);

    int atual = -1; /* nenhum processo ativo ainda */

    while (1) {
        int proximo = processo_ativo();

        if (proximo != atual) {
            /* Para o processo atual, se houver */
            if (atual != -1)
                kill(pid[atual], SIGSTOP);

            /* Continua o próximo */
            atual = proximo;
            kill(pid[atual], SIGCONT);

            struct timeval _t;
            gettimeofday(&_t, NULL);
            printf("--- Escalonador: P%d ativo (segundo %ld do minuto)\n",
                   atual, _t.tv_sec % 60);
            fflush(stdout);
        }

        usleep(100000); /* poll a cada 100 ms */
    }

    return 0;
}
