#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>




int main(){
    int n=1;
    int status=189;

    if(fork()!=0){
        for(int i=0;i<1000;i++){
            n++;
            printf("processo pai, pid=%d, n=%d\n",getpid(),n);
        }
        
        waitpid(-1,&status,0);
    }
    else{
        if(fork()!=0){
            for(int i=0;i<1000;i++){
                n+=10;
                printf("processo filho, pid=%d, n=%d\n",getpid(),n);
            }
            waitpid(-1,&status,0);
        }
        else{
            for(int i=0;i<1000;i++){
                n+=100;
                printf("processo neto, pid=%d, n=%d\n",getpid(),n);
            }
            
        }
    }
    return 0;
    
}