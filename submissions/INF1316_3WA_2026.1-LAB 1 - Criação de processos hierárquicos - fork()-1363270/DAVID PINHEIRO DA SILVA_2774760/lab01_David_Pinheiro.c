#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main (void){
    int n = 1;
    int status;

    if (fork() != 0) {
        /* Parent code */
        for(int i = 0; i< 1000; i++){
            n++;
            printf("Processo pai, pid=%d, n=%d\n",getpid(),n);
        }
        waitpid( -1, &status, 0);
    } else {
        /* Child code */
        if (fork() != 0) {
            /* Child/Parent code */
            for(int i = 0; i < 1000; i++){    
                n+=10;
                printf("Processo filho, pid=%d, n=%d\n",getpid(),n);
            }
            waitpid( -1, &status, 0);
        } else {
            /* Child/Grandson code */    
            for(int i = 0; i< 1000; i++){
                n+=100;
                printf("Processo neto, pid=%d, n=%d\n",getpid(),n);
            }
        }    
    }

    return 0;
}