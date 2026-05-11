#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main (void){
    int n = 1;
    int status;

    if (fork() != 0) {
        /* Parent code */
        if (fork() != 0) {
            if (fork() != 0) {
            } else {
            /* Child 3 code */    
                for(int i = 0; i < 1000; i++){    
                    n+=100;
                    printf("Processo filho 3 , pid=%d, n=%d\n",getpid(),n);
                }
            }
        } else {
            /* Child 2 code */
            for(int i = 0; i < 1000; i++){    
                n+=10;
                printf("Processo filho 2 , pid=%d, n=%d\n",getpid(),n);
            }    
        }
        waitpid( -1, &status, 0);
    } else {
        /* Child 1 code */    
        for(int i = 0; i < 1000; i++){    
            n+=1;
            printf("Processo filho 1 , pid=%d, n=%d\n",getpid(),n);
        }
    }

    return 0;
}