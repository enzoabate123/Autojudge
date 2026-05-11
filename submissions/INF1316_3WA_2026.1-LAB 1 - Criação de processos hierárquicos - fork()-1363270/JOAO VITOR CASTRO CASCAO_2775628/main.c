#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    pid_t pid_filho, pid_neto;

    int n = 1;
    int i;
    pid_filho = fork();

    if (pid_filho == 0){
        // FILHO 
        i = 0;
        while(i < 1000){
            n += 10;
            i++;

        }
        printf("Filho PID = %d n = %d\n", getpid(), n);

        pid_neto = fork();

        if (pid_neto == 0){
            // NETO
            i = 0;
            while(i<1000){
                i++;
                n += 100;
            }
            printf("Neto PID = %d n = %d\n", getpid(), n);
            exit(0);
        }
        wait(NULL); // Filho espera o Neto
        exit(0);    // Filho termina
    } 

    else {
        i = 0;
        while(i < 1000){
            n++;
            i++;
        }
        printf("Pai PID = %d n = %d\n", getpid(), n);
        wait(NULL); // Filho espera o Neto
    }

    return 0;
}