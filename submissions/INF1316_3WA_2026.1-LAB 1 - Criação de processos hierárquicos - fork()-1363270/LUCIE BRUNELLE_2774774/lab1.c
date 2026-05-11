#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
    int n = 1;
    int pid_f, pid_n;

    pid_f = fork();

    if (pid_f > 0){         //processo pai
        for (int i=0; i<1000; i++){
            n+=1;
        };
        printf("processo pai, pid=%d, n=%d\n", getpid(), n);
        waitpid(-1, NULL, 0);
    }

    else if (pid_f == 0) {  //processo filho
        for (int i=0; i<1000; i++){
            n+=10;
        };

        pid_n = fork();
               
        if (pid_n > 0){   
            printf("processo filho, pid=%d, n=%d\n", getpid(), n);
            waitpid(-1, NULL, 0);
        }

        else if (pid_n == 0){            //processo neto
            for (int i=0; i<1000; i++){
                    n+=100;
            };
            printf("processo neto, pid=%d, n=%d\n", getpid(), n);
            exit(0);
        }
        exit(0);
    }
    return 0;
}