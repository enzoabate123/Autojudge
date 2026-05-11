#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    int i;
    pid_t pid;
    pid_t filhos[3]; 

    for (i = 0; i < 3; i++) {
        pid = fork();

        if (pid < 0) {
            printf("Erro ao criar processo.\n");
            exit(1);
        }

        if (pid == 0) {
           
            if (i == 0) {
                for (int j = 0; j < 1000; j++) n += 1;
                printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
            }
            else if (i == 1) {
                for (int j = 0; j < 1000; j++) n += 10;
                printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
            }
            else if (i == 2) {
                for (int j = 0; j < 1000; j++) n += 100;
                printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
            }

            exit(0);
        }
        else {
            
            filhos[i] = pid;
        }
    }

    
    for (i = 0; i < 3; i++) {
        waitpid(filhos[i], NULL, 0);
    }


    return 0;
}