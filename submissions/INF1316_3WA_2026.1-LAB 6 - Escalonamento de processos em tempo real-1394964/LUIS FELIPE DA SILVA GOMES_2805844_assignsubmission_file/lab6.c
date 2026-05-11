#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>

void processo_filho(const char *nome) {
    while (1) {
        printf("[%s] executando...\n", nome);
        fflush(stdout);
        sleep(1);
    }
}

int main() {
    pid_t p1, p2, p3;
    struct timeval T;
    int estado_atual = -1; 
    

    p1 = fork();
    if (p1 < 0) {
        perror("Erro no fork de p1");
        exit(1);
    }
    if (p1 == 0) {
        processo_filho("P1");
        exit(0);
    }

    p2 = fork();
    if (p2 < 0) {
        perror("Erro no fork de p2");
        exit(1);
    }
    if (p2 == 0) {
        processo_filho("P2");
        exit(0);
    }

    p3 = fork();
    if (p3 < 0) {
        perror("Erro no fork de p3");
        exit(1);
    }
    if (p3 == 0) {
        processo_filho("P3");
        exit(0);
    }

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    while (1) {
        gettimeofday(&T, NULL);
        int s = T.tv_sec % 60;

        if (s >= 5 && s < 25) {
            if (estado_atual != 1) {
                kill(p2, SIGSTOP);
                kill(p3, SIGSTOP);
                kill(p1, SIGCONT);
                estado_atual = 1;
                printf("segundo %d: P1 ativo\n", s);
            }
        }
        else if (s >= 45 && s < 60) {
            if (estado_atual != 2) {
                kill(p1, SIGSTOP);
                kill(p3, SIGSTOP);
                kill(p2, SIGCONT);
                estado_atual = 2;
                printf("segundo %d: P2 ativo\n", s);
            }
        }
        else {
            if (estado_atual != 3) {
                kill(p1, SIGSTOP);
                kill(p2, SIGSTOP);
                kill(p3, SIGCONT);
                estado_atual = 3;
                printf("segundo %d: P3 ativo\n", s);
            }
        }

        usleep(100000); 
    }

    return 0;
}