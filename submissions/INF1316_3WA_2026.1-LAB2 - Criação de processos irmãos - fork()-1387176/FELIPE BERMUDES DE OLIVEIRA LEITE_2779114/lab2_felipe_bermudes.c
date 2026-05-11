#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid_filho1, pid_filho2, pid_filho3;

    // 1 filho
    pid_filho1 = fork();
    
    if (pid_filho1 < 0) {
        fprintf(stderr, "Erro ao criar o filho 1.\n");
        exit(1);
        
    } else if (pid_filho1 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 1;
        }
        
        printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
        exit(0); // Termina para não executar o código restante do Pai
    }

    // 2 filho (o primeiro nao vai ter chego aqui)
    pid_filho2 = fork();
    
    if (pid_filho2 < 0) {
        fprintf(stderr, "Erro ao criar o filho 2.\n");
        exit(1);
        
    } else if (pid_filho2 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 10;
        }
        
        printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
        exit(0); 
    }

    // 3 filho (o segundo e primeiro vão ter encerrado antes)
    pid_filho3 = fork();
    
    if (pid_filho3 < 0) {
        fprintf(stderr, "Erro ao criar o filho 3.\n");
        exit(1);
        
    } else if (pid_filho3 == 0) {
        for (int i = 0; i < 1000; i++) {
            n += 100;
        }
        
        printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
        exit(0);
    }
    
    // wait esperando os 3 filhos
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }
    
    printf("Processo pai (pid=%d) encerrando, todos os filhos terminaram.\n", getpid());

    return 0;
}