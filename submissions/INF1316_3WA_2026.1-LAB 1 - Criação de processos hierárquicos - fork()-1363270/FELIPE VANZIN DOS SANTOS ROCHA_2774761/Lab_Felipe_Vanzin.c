//Felipe Vanzin dos Santos Rocha
//Matricula: 2411194

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() 
{
    int n = 1;
    pid_t pid_filho, pid_neto;

    pid_filho = fork();                                     // CRIA PID

    if (pid_filho < 0)
    {                                    
        printf("Falha no fork do filho\n");
        return 1;
    }

    if (pid_filho == 0)                                     //  FILHO
    {
        pid_neto = fork();

        if (pid_neto < 0) {
            printf("Falha no fork do neto\n");
            exit(1);
        }

        if (pid_neto == 0) {                                //  NETO
            for (int i = 0; i < 1000; i++) {
                printf("Neto: %d\n", n);
                n += 100;
            }
            printf("processo neto, pid=%d, n=%d\n", getpid(), n);
            exit(0);
        } 
        
        else {
            for (int i = 0; i < 1000; i++) {
                printf("Filho: %d\n", n);
                n += 10;
            }
            wait(NULL); 
            printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            exit(0);
        }

    } 
    
    else {
                                                            //  PAI
        for (int i = 0; i < 1000; i++) {
            printf("Pai: %d\n", n);
            n += 1;
        }
        wait(NULL); 
        printf("processo pai, pid=%d, n=%d\n", getpid(), n);
    }

    return 0;
}