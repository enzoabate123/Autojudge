/* Exercício 5 - Escalonador (coordenador) com preempcao de 2 filhos */
/*
 * O pai cria 2 filhos que executam um programa com loop eterno.
 * O pai realiza preempcao: executa um filho por 1 segundo, para ele,
 * executa o outro por 1 segundo, para ele, e assim por diante.
 * Apos 15 segundos o pai mata os dois filhos e termina.
 *
 * A preempcao e realizada usando os sinais:
 * - SIGSTOP: para (suspende) um processo
 * - SIGCONT: continua (acorda) um processo parado
 * - SIGKILL: mata um processo (ao final)
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define TEMPO_TOTAL 15   /* tempo total de execucao do escalonador */
#define QUANTUM 1        /* tempo de execucao de cada filho (segundos) */

void alarmHandler(int sinal);

int tempo_restante;
int continuar = 1;

int main(void)
{
    pid_t filho1, filho2;
    int turno = 0; /* 0 = filho1 executa, 1 = filho2 executa */
    int segundos_passados = 0;

    /* Cria filho 1 */
    filho1 = fork();
    if (filho1 < 0)
    {
        perror("Erro ao criar filho 1");
        exit(-1);
    }
    if (filho1 == 0)
    {
        /* Processo filho 1 - executa programa com loop eterno */
        char *args[] = {"./filho_loop", NULL};
        execvp(args[0], args);
        perror("execvp filho 1 falhou");
        exit(-1);
    }

    /* Cria filho 2 */
    filho2 = fork();
    if (filho2 < 0)
    {
        perror("Erro ao criar filho 2");
        kill(filho1, SIGKILL);
        exit(-1);
    }
    if (filho2 == 0)
    {
        /* Processo filho 2 - executa programa com loop eterno */
        char *args[] = {"./filho_loop", NULL};
        execvp(args[0], args);
        perror("execvp filho 2 falhou");
        exit(-1);
    }

    /* === Processo Pai (Escalonador) === */
    printf("=== ESCALONADOR INICIADO ===\n");
    printf("Pai PID: %d\n", getpid());
    printf("Filho 1 PID: %d\n", filho1);
    printf("Filho 2 PID: %d\n", filho2);
    printf("Tempo total: %d segundos | Quantum: %d segundo(s)\n\n", TEMPO_TOTAL, QUANTUM);

    /* Inicialmente, para os dois filhos */
    kill(filho1, SIGSTOP);
    kill(filho2, SIGSTOP);

    while (segundos_passados < TEMPO_TOTAL)
    {
        if (turno == 0)
        {
            /* Executa filho 1, filho 2 fica parado */
            printf("[t=%02d] Executando Filho 1 (PID %d)\n", segundos_passados, filho1);
            kill(filho1, SIGCONT);
        }
        else
        {
            /* Executa filho 2, filho 1 fica parado */
            printf("[t=%02d] Executando Filho 2 (PID %d)\n", segundos_passados, filho2);
            kill(filho2, SIGCONT);
        }

        /* Espera o quantum (1 segundo) */
        sleep(QUANTUM);

        /* Para o processo que estava executando */
        if (turno == 0)
            kill(filho1, SIGSTOP);
        else
            kill(filho2, SIGSTOP);

        /* Alterna o turno */
        turno = 1 - turno;
        segundos_passados += QUANTUM;
    }

    /* Tempo esgotado - mata os dois filhos */
    printf("\n=== TEMPO ESGOTADO (%d segundos) ===\n", TEMPO_TOTAL);
    printf("Matando Filho 1 (PID %d)...\n", filho1);
    kill(filho1, SIGKILL);
    printf("Matando Filho 2 (PID %d)...\n", filho2);
    kill(filho2, SIGKILL);

    /* Espera os filhos terminarem para evitar zumbis */
    waitpid(filho1, NULL, 0);
    waitpid(filho2, NULL, 0);

    printf("Escalonador finalizado com sucesso.\n");

    return 0;
}
