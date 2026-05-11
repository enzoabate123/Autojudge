#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define DURACAO_TOTAL   15   /* pai roda por 15 segundos */
#define QUANTUM          1   /* cada filho executa por 1 segundo */

int main(void) {
    pid_t pid1, pid2;
    int   rodando = 1;
    int   ciclo   = 0;
    time_t inicio, agora;
    char *args[] = {"./loop_infinito", NULL};

    printf("ESCALONADOR (PID %d): iniciando\n", getpid());

    /*  Cria filho 1  */
    pid1 = fork();
    if (pid1 < 0) { perror("fork filho1"); exit(1); }

    if (pid1 == 0) {
        /* FILHO 1 */
        execvp("./loop_infinito", args);
        perror("execvp filho1");
        exit(1);
    }

    /* Cria filho 2 */
    pid2 = fork();
    if (pid2 < 0) {
        perror("fork filho2");
        kill(pid1, SIGKILL);
        exit(1);
    }

    if (pid2 == 0) {
        /* FILHO 2 */
        execvp("./loop_infinito", args);
        perror("execvp filho2");
        exit(1);
    }

    /* PAI (escalonador) */
    printf("ESCALONADOR: filho1 PID=%d  filho2 PID=%d\n", pid1, pid2);

    /* Pausa */
    usleep(100000);

    /* Inicia com filho2 pausado, filho1 rodando */
    kill(pid2, SIGSTOP);
    printf("ESCALONADOR: filho2 pausado inicialmente\n\n");

    inicio = time(NULL);

    while (rodando) {
        agora = time(NULL);
        if (difftime(agora, inicio) >= DURACAO_TOTAL) {
            rodando = 0;
            break;
        }

        ciclo++;

        /*  roda filho1 por 1 segundo */
        printf("[Ciclo %2d | t=%2.0fs] FILHO1 rodando... FILHO2 pausado\n",
               ciclo, difftime(agora, inicio));
        kill(pid1, SIGCONT);   /* garante que filho1 está rodando */
        kill(pid2, SIGSTOP);   /* pausa filho2 */
        sleep(QUANTUM);

        agora = time(NULL);
        if (difftime(agora, inicio) >= DURACAO_TOTAL) break;

        ciclo++;

        /* Ciclo: roda filho2 por 1 segundo */
        printf("[Ciclo %2d | t=%2.0fs] FILHO1 pausado... FILHO2 rodando\n",
               ciclo, difftime(agora, inicio));
        kill(pid1, SIGSTOP);   /* pausa filho1                    */
        kill(pid2, SIGCONT);   /* garante que filho2 está rodando */
        sleep(QUANTUM);
    }

    /* mata os filhos */
    printf("\nESCALONADOR: 15 segundos concluidos. Matando filhos...\n");

    /* Retoma antes de matar */
    kill(pid1, SIGCONT);
    kill(pid2, SIGCONT);
    usleep(10000);

    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);

    /* Coleta os filhos */
    int status;
    waitpid(pid1, &status, 0);
    printf("ESCALONADOR: filho1 (PID %d) encerrado\n", pid1);

    waitpid(pid2, &status, 0);
    printf("ESCALONADOR: filho2 (PID %d) encerrado\n", pid2);

    printf("ESCALONADOR: terminando normalmente.\n");
    return 0;
}