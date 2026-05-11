#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

pid_t p1, p2, p3;

void terminar_filhos(int sig)
{
    kill(p1, SIGTERM);
    kill(p2, SIGTERM);
    kill(p3, SIGTERM);

    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);
    waitpid(p3, NULL, 0);

    exit(0);
}

void processo_filho(const char *nome)
{
    struct timeval t;

    /* O filho já nasce parado */
    raise(SIGSTOP);

    while (1)
    {
        gettimeofday(&t, NULL);
        printf("%s executando... tempo = %ld s\n", nome, t.tv_sec);
        fflush(stdout);
        usleep(500000); /* 0,5 s só para não poluir tanto a tela */
    }
}

int main()
{
    struct timeval T;
    int estado_atual = 0; 
    /*
        1 -> P1 executando
        2 -> P2 executando
        3 -> P3 executando
    */

    signal(SIGINT, terminar_filhos);

    p1 = fork();
    if (p1 < 0)
    {
        perror("Erro no fork de P1");
        exit(1);
    }
    if (p1 == 0)
    {
        processo_filho("P1");
        exit(0);
    }

    p2 = fork();
    if (p2 < 0)
    {
        perror("Erro no fork de P2");
        exit(1);
    }
    if (p2 == 0)
    {
        processo_filho("P2");
        exit(0);
    }

    p3 = fork();
    if (p3 < 0)
    {
        perror("Erro no fork de P3");
        exit(1);
    }
    if (p3 == 0)
    {
        processo_filho("P3");
        exit(0);
    }

    printf("Escalonador iniciado.\n");
    printf("P1 = %d, P2 = %d, P3 = %d\n", p1, p2, p3);
    printf("Pressione Ctrl+C para encerrar.\n");

    while (1)
    {
        gettimeofday(&T, NULL);

        int segundo_do_minuto = T.tv_sec % 60;

        if (segundo_do_minuto >= 5 && segundo_do_minuto < 25)
        {
            /* Executa P1 */
            if (estado_atual != 1)
            {
                kill(p1, SIGCONT);
                kill(p2, SIGSTOP);
                kill(p3, SIGSTOP);
                estado_atual = 1;
                printf(">>> [%02d s] Escalonando P1\n", segundo_do_minuto);
            }
        }
        else if (segundo_do_minuto >= 45 && segundo_do_minuto < 60)
        {
            /* Executa P2 */
            if (estado_atual != 2)
            {
                kill(p1, SIGSTOP);
                kill(p2, SIGCONT);
                kill(p3, SIGSTOP);
                estado_atual = 2;
                printf(">>> [%02d s] Escalonando P2\n", segundo_do_minuto);
            }
        }
        else
        {
            /* Executa P3 */
            if (estado_atual != 3)
            {
                kill(p1, SIGSTOP);
                kill(p2, SIGSTOP);
                kill(p3, SIGCONT);
                estado_atual = 3;
                printf(">>> [%02d s] Escalonando P3\n", segundo_do_minuto);
            }
        }

        usleep(100000); /* verifica a cada 0,1 s */
    }

    return 0;
}