#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main() {
    pid_t f1, f2;

    // filho 1
    if ((f1 = fork()) == 0) {
        //loop eterno
        char *args[] = {"sh", "-c", "while true; do echo 'Filho 1 rodando...'; sleep 1; done", NULL};
        execvp(args[0], args);
    }

    // filho 2
    if ((f2 = fork()) == 0) {
        char *args[] = {"sh", "-c", "while true; do echo '     Filho 2 rodando...'; sleep 1; done", NULL};
        execvp(args[0], args);
    }

    // pai
    printf("Coordenador iniciado. Fazendo preempcao por 15 segundos.\n");
    
    // pausa os dois no instante zero para comecar sincronizado
    kill(f1, SIGSTOP); // SIGSTOP para o processo 
    kill(f2, SIGSTOP);

    int turno_f1 = 1;

    // loop de 15 segundos
    for (int i = 0; i < 15; i++) {
        if (turno_f1) {
            kill(f2, SIGSTOP);  // interrompe o filho 2
            kill(f1, SIGCONT);  // continua o filho 1 
        } else {
            kill(f1, SIGSTOP);  // interrompe o filho 1
            kill(f2, SIGCONT);  // continua o filho 2 
        }
        
        sleep(1); // filho ativo roda 1s na CPU
        turno_f1 = !turno_f1; // inverte para o prox loop
    }

    // mata geral depois de 15s
    printf("\nTempo limite de 15s atingido. Encerrando os filhos.\n");
    kill(f1, SIGKILL); [cite: 347]
    kill(f2, SIGKILL); [cite: 347]

    // limpa
    wait(NULL);
    wait(NULL);
    printf("Coordenador finalizado com sucesso.\n");

    return 0;
}