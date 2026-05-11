#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <signal.h>
#include <sys/types.h>


void tarefa_filho(const char *nome) {
    while(1) {
        printf("Processo %s executando...\n", nome);
        sleep(1); 
    }
}

int main() {
    pid_t p1, p2, p3;

    p1 = fork();
    if (p1 == 0) {
        tarefa_filho("P1");
        exit(0);
    }

    p2 = fork();
    if (p2 == 0) {
        tarefa_filho("P2");
        exit(0);
    }

    p3 = fork();
    if (p3 == 0) {
        tarefa_filho("P3");
        exit(0);
    }

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    struct timeval T;
    
    int executando_atual = 0; 

    printf("Escalonador iniciado. Pressione Ctrl+C para encerrar.\n");
    while(1) {
        gettimeofday(&T, NULL);
        
        int seg = T.tv_sec % 60;

        int proximo_executar = 0;

        if (seg >= 5 && seg < 25) {
            proximo_executar = 1;
        } else if (seg >= 45 && seg < 60) {
            proximo_executar = 2;
        } else {
            proximo_executar = 3;
        }

        if (proximo_executar != executando_atual) {
            if (executando_atual == 1) kill(p1, SIGSTOP);
            if (executando_atual == 2) kill(p2, SIGSTOP);
            if (executando_atual == 3) kill(p3, SIGSTOP);
            if (proximo_executar == 1) {
                printf("\n[%02d s] Escalonador: Parando demais, iniciando P1\n", seg);
                kill(p1, SIGCONT);
            } else if (proximo_executar == 2) {
                printf("\n[%02d s] Escalonador: Parando demais, iniciando P2\n", seg);
                kill(p2, SIGCONT);
            } else if (proximo_executar == 3) {
                printf("\n[%02d s] Escalonador: Parando demais, iniciando P3\n", seg);
                kill(p3, SIGCONT);
            }
            executando_atual = proximo_executar;
        }
        usleep(500000); 
    }

    return 0;
}