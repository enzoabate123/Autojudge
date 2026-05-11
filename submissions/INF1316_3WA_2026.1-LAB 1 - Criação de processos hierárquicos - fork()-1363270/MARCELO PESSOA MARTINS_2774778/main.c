#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t pid = fork();
    if (pid < 0) { 
        perror("Falha no fork");
        exit(1);
    }

    else if (pid > 0) { // PAI
        for(int i = 0; i < 1000; i++) {
            n++;
        }
        printf("processo pai, pid=%d, n=%d\n", getpid(), n);
        waitpid(pid, 0, 0);
    }

    else { // FILHO
        pid = fork();
        if (pid < 0) { 
            perror("Falha no fork");
            exit(1);
        }

        else if (pid > 0) {
            for(int i = 0; i < 1000; i++) {
                n += 10;
            }
            printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            waitpid(pid, 0, 0);
            exit(0);
        }

        else { //NETO
            for(int i = 0; i < 1000; i++) {
                n += 100;
            }
            printf("processo neto, pid=%d, n=%d\n", getpid(), n);
            exit(0);
        }
    }
    return 0;
}