#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1, j = 1;
    for(int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) { 
            perror("Falha no fork");
            exit(1);
        }
        else if (pid > 0) { // PAI
            j *= 10;
        }
        else { // FILHO
            for(int k = 0; k < 1000; k++) {
                n += j;
                //printf("processo filho%d, pid=%d, n=%d iteracao %d\n", i+1, getpid(), n, k);
            }
            printf("processo filho%d, pid=%d, n=%d\n", i+1, getpid(), n);
            exit(0);
        }
    }
    while(wait(NULL) != -1);
    return 0;
}