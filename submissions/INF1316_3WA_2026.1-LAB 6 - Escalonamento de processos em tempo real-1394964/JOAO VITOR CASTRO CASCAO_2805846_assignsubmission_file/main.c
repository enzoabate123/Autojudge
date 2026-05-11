#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

void processo_filho(const char *nome, int id);
long obter_segundos_no_minuto(void);
void enviar_sinal(pid_t pid, int sig, const char *nome_proc, const char *acao);


// Cada filho executa um loop infinito aguardando sinais e imprime uma mensagem a cada segundo
void processo_filho(const char *nome, int id)
{
    // Ignora SIGSTOP explicitamente não é possível (é sinal do kernel)
    while (1) {
        printf("[%s] executando...\n", nome);
        fflush(stdout);
        sleep(1);
    }
}

 // Retorna quantos segundos já se passaram no minuto atual
long obter_segundos_no_minuto(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long)(tv.tv_sec % 60);
}

//Envia sinal a um processo e exibe log
void enviar_sinal(pid_t pid, int sig, const char *nome_proc, const char *acao)
{
    if (kill(pid, sig) == -1) {
        perror("kill");
    } else {
        printf("[ESCALONADOR] %s -> %s\n", acao, nome_proc);
        fflush(stdout);
    }
}

//main 
int main(void)
{
    pid_t pid1, pid2, pid3;
    int estado_p1 = 0; /* 0 = parado, 1 = rodando */
    int estado_p2 = 0;
    int estado_p3 = 0;

    printf("=== Escalonador de Tempo Real – LAB 6 ===\n");
    printf("Politica:\n");
    printf("  P1: segundos [5, 25)  do minuto\n");
    printf("  P2: segundos [45, 60) do minuto\n");
    printf("  P3: todos os outros instantes\n\n");
    fflush(stdout);

    // Cria P1 
    pid1 = fork();
    if (pid1 < 0) { perror("fork P1"); exit(EXIT_FAILURE); }
    if (pid1 == 0) {
        processo_filho("P1", 1);
        exit(0);
    }

    // Cria P2
    pid2 = fork();
    if (pid2 < 0) { perror("fork P2"); exit(EXIT_FAILURE); }
    if (pid2 == 0) {
        processo_filho("P2", 2);
        exit(0);
    }

    // Cria P3
    pid3 = fork();
    if (pid3 < 0) { perror("fork P3"); exit(EXIT_FAILURE); }
    if (pid3 == 0) {
        processo_filho("P3", 3);
        exit(0);
    }

    /* Suspende todos imediatamente; o escalonador decide quem roda */
    kill(pid1, SIGSTOP);
    kill(pid2, SIGSTOP);
    kill(pid3, SIGSTOP);
    estado_p1 = estado_p2 = estado_p3 = 0;

    printf("[ESCALONADOR] PIDs: P1=%d  P2=%d  P3=%d\n\n", pid1, pid2, pid3);
    fflush(stdout);

     // Loop principal do escalonador
     // Verifica o segundo atual no minuto a cada 500 ms e
     // decide quais processos devem estar rodando.

     while (1) {
        long seg = obter_segundos_no_minuto();

        /* Determina quem DEVE estar rodando */
        int deve_p1 = (seg >= 5  && seg < 25);
        int deve_p2 = (seg >= 45 && seg < 60);
        int deve_p3 = !deve_p1 && !deve_p2;

        // P1
        if (deve_p1 && !estado_p1) {
            enviar_sinal(pid1, SIGCONT, "P1", "CONTINUA");
            estado_p1 = 1;
        } else if (!deve_p1 && estado_p1) {
            enviar_sinal(pid1, SIGSTOP, "P1", "PARA   ");
            estado_p1 = 0;
        }

        // P2
        if (deve_p2 && !estado_p2) {
            enviar_sinal(pid2, SIGCONT, "P2", "CONTINUA");
            estado_p2 = 1;
        } else if (!deve_p2 && estado_p2) {
            enviar_sinal(pid2, SIGSTOP, "P2", "PARA   ");
            estado_p2 = 0;
        }

        // P3
        if (deve_p3 && !estado_p3) {
            enviar_sinal(pid3, SIGCONT, "P3", "CONTINUA");
            estado_p3 = 1;
        } else if (!deve_p3 && estado_p3) {
            enviar_sinal(pid3, SIGSTOP, "P3", "PARA   ");
            estado_p3 = 0;
        }

        usleep(500000);
    }

    /* Nunca alcançado, mas boa prática */
    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);
    kill(pid3, SIGKILL);
    return 0;
}