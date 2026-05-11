#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    pid_t pid_filho, pid_filho2, pid_filho3;

    int n = 1;
    int i;
    pid_filho = fork();

    if (pid_filho == 0){
        // FILHO 
        i = 0;
        while(i < 1000){
            n += 1;
            i++;
        }

        printf("Somei 1000 a n\n");
        printf("Filho 1 PID = %d n = %d\n", getpid(), n);
        exit(0);    // Filho termina
    } 

    pid_filho2 = fork();

    if (pid_filho2 == 0){
        // FILHO 
        i = 0;
        while(i < 1000){
            n += 10;
            i++;
        }
        printf("Somei 10000 a n\n");
        printf("Filho 2 PID = %d n = %d\n", getpid(), n);
        exit(0);    // Filho termina
    }

    pid_filho3 = fork();

    if (pid_filho3 == 0){
        // FILHO 
        i = 0;
        while(i < 1000){
            n += 100;
            i++;
        }

        printf("Somei 100000 a n\n");
        printf("Filho 3 PID = %d n = %d\n", getpid(), n);
        exit(0);    // Filho termina
    } 

    // Loop do pai para esperar os 3 filhos
    for(i = 0; i < 3; i++) {
        wait(NULL);
    }

    printf("Pai termina\n");

    return 0;
}