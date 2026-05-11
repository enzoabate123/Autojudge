/* lab6.c
 * Escalonador de processos de tempo real (REAL-TIME).
 *
 * Politica de escalonamento (por minuto, a partir do minuto cheio):
 *   P1: inicia apos 5s  e executa por 20s  (segundos 5  a 25)
 *   P2: inicia apos 45s e executa por 15s  (segundos 45 a 60)
 *   P3: executa quando nem P1 nem P2 executam
 *       (segundos 0 a 5 e segundos 25 a 45)
 *
 * Mecanismo: SIGSTOP para suspender, SIGCONT para retomar.
 * Referencia de tempo: gettimeofday(&T, NULL), T.tv_sec % 60.
 *
 * INF1316 - Sistemas Operacionais
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

#define EVER ;;

/* PIDs globais para uso no handler de encerramento */
pid_t pid1, pid2, pid3;

/* Handler para Ctrl-C: mata os filhos antes de sair */
void encerrar(int sinal)
{
    printf("\n[escalonador] Sinal %d recebido. Encerrando filhos...\n", sinal);
    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);
    kill(pid3, SIGKILL);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);
    printf("[escalonador] Filhos encerrados. Saindo.\n");
    exit(0);
}

int main(void)
{
    struct timeval T;
    long seg_no_minuto;
    int rodando = 0;   /* 0 = nenhum iniciado ainda, 1 = P1, 2 = P2, 3 = P3 */

    char *args1[] = {"./processo", "1", NULL};
    char *args2[] = {"./processo", "2", NULL};
    char *args3[] = {"./processo", "3", NULL};

    /* Captura Ctrl-C para encerrar filhos corretamente */
    signal(SIGINT, encerrar);

    /* --- Cria P1 --- */
    pid1 = fork();
    if (pid1 < 0) { perror("fork P1"); exit(1); }
    if (pid1 == 0) {
        execvp("./processo", args1);
        perror("execvp P1");
        exit(1);
    }

    /* --- Cria P2 --- */
    pid2 = fork();
    if (pid2 < 0) { perror("fork P2"); kill(pid1, SIGKILL); exit(1); }
    if (pid2 == 0) {
        execvp("./processo", args2);
        perror("execvp P2");
        exit(1);
    }

    /* --- Cria P3 --- */
    pid3 = fork();
    if (pid3 < 0) { perror("fork P3"); kill(pid1, SIGKILL); kill(pid2, SIGKILL); exit(1); }
    if (pid3 == 0) {
        execvp("./processo", args3);
        perror("execvp P3");
        exit(1);
    }

    /* Para todos os filhos imediatamente apos a criacao */
    kill(pid1, SIGSTOP);
    kill(pid2, SIGSTOP);
    kill(pid3, SIGSTOP);

    printf("[escalonador] Iniciado. PIDs: P1=%d, P2=%d, P3=%d\n", pid1, pid2, pid3);
    printf("[escalonador] Politica:\n");
    printf("  P1: segundos  5 a 25 do minuto (I=5s, D=20s)\n");
    printf("  P2: segundos 45 a 60 do minuto (I=45s, D=15s)\n");
    printf("  P3: demais momentos (0-5s e 25-45s)\n\n");
    fflush(stdout);

    /* --- Loop de escalonamento --- */
    for(EVER) {
        gettimeofday(&T, NULL);
        seg_no_minuto = T.tv_sec % 60;

        /* Determina qual processo deve estar rodando agora */
        int deve_rodar;
        if (seg_no_minuto >= 5 && seg_no_minuto < 25)
            deve_rodar = 1;   /* P1 ativo: segundos 5 a 24 */
        else if (seg_no_minuto >= 45)
            deve_rodar = 2;   /* P2 ativo: segundos 45 a 59 */
        else
            deve_rodar = 3;   /* P3 ativo: segundos 0-4 e 25-44 */

        /* Troca de contexto somente quando necessario */
        if (deve_rodar != rodando) {

            /* Suspende o processo atual */
            if (rodando == 1) {
                kill(pid1, SIGSTOP);
                printf("[%lds] STOP P1 (pid=%d)\n", seg_no_minuto, pid1);
            } else if (rodando == 2) {
                kill(pid2, SIGSTOP);
                printf("[%lds] STOP P2 (pid=%d)\n", seg_no_minuto, pid2);
            } else if (rodando == 3) {
                kill(pid3, SIGSTOP);
                printf("[%lds] STOP P3 (pid=%d)\n", seg_no_minuto, pid3);
            }

            /* Retoma (continua) o proximo processo */
            if (deve_rodar == 1) {
                kill(pid1, SIGCONT);
                printf("[%lds] CONT P1 (pid=%d) -- executa por 20s\n", seg_no_minuto, pid1);
            } else if (deve_rodar == 2) {
                kill(pid2, SIGCONT);
                printf("[%lds] CONT P2 (pid=%d) -- executa por 15s\n", seg_no_minuto, pid2);
            } else {
                kill(pid3, SIGCONT);
                printf("[%lds] CONT P3 (pid=%d)\n", seg_no_minuto, pid3);
            }
            fflush(stdout);

            rodando = deve_rodar;
        }

        /* Verifica o relogio a cada 100ms para reacao rapida na troca */
        usleep(100000);
    }

    return 0;
}
