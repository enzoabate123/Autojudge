#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){

    int n = 1;

    pid_t filho = fork();

    if (filho == 0){
        pid_t neto = fork();

        if (neto == 0){
            for (int i = 0; i < 1000; i++){
                printf("\nprocesso neto, pid = %d, n= %d\n", getpid(), n);
                n += 100;
            }
           //printf("\nprocesso neto, pid = %d, n= %d\n", getpid(), n);
        }

        if (neto > 0){
            waitpid(neto, NULL, 0);
            for (int i = 0; i < 1000; i++){
                printf("\nprocesso filho, pid = %d, n= %d\n", getpid(), n);
                n += 10;
            }
            //printf("\nprocesso filho, pid = %d, n= %d\n", getpid(), n);
        }
    }
    else{
        waitpid(filho, NULL, 0);
        for (int i = 0; i < 1000; i++){
            printf("\nprocesso pai, pid = %d, n= %d\n", getpid(), n);
            n += 1;
        }
        //printf("\nprocesso pai, pid = %d, n= %d\n", getpid(), n);
    }
}