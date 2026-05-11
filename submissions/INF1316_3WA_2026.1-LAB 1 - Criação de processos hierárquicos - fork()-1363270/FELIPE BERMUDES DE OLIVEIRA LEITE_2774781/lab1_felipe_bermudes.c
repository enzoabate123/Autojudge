//Felipe Bermudes
//2421786

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid_filho, pid_neto;

    pid_filho = fork(); //criando o filho

    if (pid_filho < 0) {
        fprintf(stderr, "Erro ao criar o processo filho.\n");
        exit(1);
    } 
    else if (pid_filho > 0) {
        //loop para executar a parte do pai
        for (int i = 0; i < 1000; i++) {
            n += 1;
        }
        
        printf("processo pai, pid=%d, n=%d\n", getpid(), n);

        // Espera o filho terminar
        wait(NULL); 
    } 
    else {
        //parte do filho
        pid_neto = fork(); //criando o neto

        if (pid_neto < 0) {
            fprintf(stderr, "Erro ao criar o processo neto.\n");
            exit(1);
        } 
        else if (pid_neto > 0) {
            //loop para executar a parte do filho
            for (int i = 0; i < 1000; i++) {
                n += 10;
            }
            
            printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            // Espera o neto terminar
            wait(NULL);
        } 
        else {
            //parte do neto e execução
            for (int i = 0; i < 1000; i++) {
                n += 100;
            }
            
            printf("processo neto, pid=%d, n=%d\n", getpid(), n);

            // Termina a execução do neto
            exit(0);
        }
    }

    return 0;
}