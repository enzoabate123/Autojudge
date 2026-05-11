//stdio.h, unistd.h, sys/wait.h, stdlib.h

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){

    //criar pai e filhos
    pid_t pid1, pid2, pid3;
    int n=1;

    //primer fillho

    pid1 = fork();

    if(pid1 == 0){
        //dentro do processo filho
        for(int i=0; i<1000; i++){
            n++; 
        }
        printf("processo filho1, pid=%d, n=%d \n", getpid(), n);
        exit(0);
    }

    pid2 = fork();

    if(pid2 == 0){
        //dentro do processo filho
        for(int i = 0; i<1000; i++){
            n+= 10;
        }
        printf("processo filho2, pid=%d, n=%d \n", getpid(), n);
        exit(0);
    }

    pid3 = fork();

    if(pid3 == 0){
        //dentro do processo filho
        for(int i = 0; i<1000; i++){
            n+= 100;
        }
        printf("processo filho3, pid=%d, n=%d \n", getpid(), n);
        exit(0);
    }

    //Pai espera por filhos
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    
        

    return 0;

}