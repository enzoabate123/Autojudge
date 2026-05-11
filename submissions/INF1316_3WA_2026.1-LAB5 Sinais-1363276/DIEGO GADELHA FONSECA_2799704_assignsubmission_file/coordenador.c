#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

pid_t filhos[2];
int ativo = 0;
int tempo_total = 0;

void alternar_processos(int sig) {
    // Para o processo que estava rodando
    kill(filhos[ativo], SIGSTOP);
    
    // Alterna o índice (0 vira 1, 1 vira 0)
    ativo = !ativo;
    
    // Retoma o outro processo
    kill(filhos[ativo], SIGCONT);
    
    tempo_total++;
    if (tempo_total < 15) {
        alarm(1); // Agenda o proximo segundo
    } else {
        printf("\nFim do escalonamento. Matando processos...\n");
        kill(filhos[0], SIGKILL);
        kill(filhos[1], SIGKILL);
        exit(0);
    }
}

int main() {
    for (int i = 0; i < 2; i++) {
        filhos[i] = fork();
        if (filhos[i] == 0) { // Codigo do Filho
            char *args[] = {"./loop", NULL}; 
            execvp(args[0], args);
            perror("Erro ao executar execvp");
            exit(1);
        }
        // Começa com os filhos parados
        kill(filhos[i], SIGSTOP);
    }

    signal(SIGALRM, alternar_processos);
    printf("Iniciando escalonador por 15 segundos...\n");
    
    // Inicia o primeiro filho e o alarme
    kill(filhos[0], SIGCONT);
    alarm(1);

    while(1) pause(); // Espera por sinais
    return 0;
}