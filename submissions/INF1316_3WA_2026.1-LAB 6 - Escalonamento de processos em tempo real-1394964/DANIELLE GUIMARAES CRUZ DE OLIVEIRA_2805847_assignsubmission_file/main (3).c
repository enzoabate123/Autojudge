#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>



void rotina_filho(char *nome) {
    while(1) {
        printf("[%s] executando na CPU...\n", nome);
        sleep(1); 
    }
}

int main() {
    __pid_t p1, p2, p3;

    if ((p1 = fork()) == 0) {
        rotina_filho("P1");
        exit(0);
    }
    if ((p2 = fork()) == 0) {
        rotina_filho("P2");
        exit(0);
    }
    if ((p3 = fork()) == 0) {
        rotina_filho("P3");
        exit(0);
    }

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    int processo_ativo = 0; 

    printf("Escalonador Real-Time iniciado! Monitorando o tempo...\n");


    int i = 0;
    while(i < 1000) {
        struct timeval T;
        gettimeofday(&T, NULL);
        
  
        int seg = T.tv_sec % 60;

        int deve_executar = 0;

        
        if (seg >= 5 && seg <= 24) {
            deve_executar = 1; 
        } else if (seg >= 45 && seg <= 59) {
            deve_executar = 2; 
        } else {
            deve_executar = 3; 
        }

       
        if (deve_executar != processo_ativo) {
         
            if (processo_ativo == 1) {
                kill(p1, SIGSTOP);
            }
            if (processo_ativo == 2) {
                kill(p2, SIGSTOP);
            }
            if (processo_ativo == 3) {
                kill(p3, SIGSTOP);
            }

            
            if (deve_executar == 1) {
                kill(p1, SIGCONT);
            }
            if (deve_executar == 2) {
                kill(p2, SIGCONT);
            }
            if (deve_executar == 3) {
                kill(p3, SIGCONT);
            }

            processo_ativo = deve_executar;
            printf("\n--- TEMPO: %02ds | MUDANÇA DE CONTEXTO: Processo P%d assumiu a CPU ---\n\n", seg, processo_ativo);
        }

        
        usleep(100000);
        i++;
    }

    return 0;
}