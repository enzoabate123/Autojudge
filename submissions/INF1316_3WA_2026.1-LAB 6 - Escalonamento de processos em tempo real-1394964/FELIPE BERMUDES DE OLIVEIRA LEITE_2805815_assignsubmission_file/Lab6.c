#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <signal.h>
#include <sys/wait.h>

void trabalho_do_filho(const char* nome) {
    while (1) {
        printf("[%s] processando - (PID: %d)\n", nome, getpid());
        sleep(1); 
    }
}

int main() {
    pid_t p1, p2, p3;

    if ((p1 = fork()) == 0) trabalho_do_filho("P1");
    if ((p2 = fork()) == 0) trabalho_do_filho("P2");
    if ((p3 = fork()) == 0) trabalho_do_filho("P3");

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    struct timeval tempo;
    int processo_rodando_agora = 0; 

    while (1) {
        gettimeofday(&tempo, NULL);
        
        int segundo_atual = tempo.tv_sec % 60;
        int proximo_a_rodar = 0;

        if (segundo_atual >= 5 && segundo_atual < 25) {
            proximo_a_rodar = 1; 
        } 
        else if (segundo_atual >= 45 && segundo_atual <= 59) {
            proximo_a_rodar = 2;
        } 
        else {
            proximo_a_rodar = 3; 
        }

        if (processo_rodando_agora != proximo_a_rodar) {
            printf("\nTROCA CONTEXTO (Segundo %d)\n", segundo_atual);

            if (processo_rodando_agora == 1) kill(p1, SIGSTOP);
            if (processo_rodando_agora == 2) kill(p2, SIGSTOP);
            if (processo_rodando_agora == 3) kill(p3, SIGSTOP);

            if (proximo_a_rodar == 1) {
                printf("Ativando P1 (vai rodar 20 segs)\n");
                kill(p1, SIGCONT);
            }
            if (proximo_a_rodar == 2) {
                printf("Ativando P2 (vai rodar 15 segs)\n");
                kill(p2, SIGCONT);
            }
            if (proximo_a_rodar == 3) {
                printf("Ativando P3 (preenchendo espacos vazios)\n");
                kill(p3, SIGCONT);
            }

            processo_rodando_agora = proximo_a_rodar;
        }

        usleep(500000); 
    }

    return 0;
}