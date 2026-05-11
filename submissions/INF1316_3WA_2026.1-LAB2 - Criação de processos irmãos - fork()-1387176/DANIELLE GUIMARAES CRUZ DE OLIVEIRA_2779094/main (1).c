#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>

int main()
{
    int n = 1;
   
    // processo irmão 1
    pid_t pidFilho1 = fork();
   
    if(pidFilho1 < 0){
        printf("Fork do primeiro filho falhou");
        exit(0);
    }
   
    if(pidFilho1==0){
        for(int i = 0; i < 1000; i++){
            n++;
            printf("\nprocesso filho1, pid=%d, n=%d\n", getpid(), n);
        }
        exit(0);
    }
   
    //processo irmão 2
    pid_t pidFilho2 = fork();
   
    if(pidFilho2 < 0){
        printf("Fork do segundo filho falhou");
        exit(0);
    }
   
    if(pidFilho2==0){
        for(int i = 0; i < 1000; i++){
            n +=10;
            printf("\nprocesso filho2, pid=%d, n=%d\n", getpid(), n);
        }
        exit(0);
    }
   
    //processo irmão 3
    pid_t pidFilho3 = fork();
   
    if(pidFilho3 < 0){
        printf("Fork do terceiro filho falhou");
        exit(0);
    }
   
    if(pidFilho3==0){
        for(int i = 0; i < 1000; i++){
            n +=100;
            printf("\nprocesso filho3, pid=%d, n=%d\n", getpid(), n);   
        }
        exit(0);
    }
   
   
    wait(NULL);
    return 0;
}