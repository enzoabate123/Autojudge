#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1; 

    int ret_filho = fork(); 

    if (ret_filho == 0){
        int ret_neto = fork();

        if (ret_neto == 0){
            // processo neto
            for (int i = 0; i < 1000; i++){
                n+=100;
                printf("Contagem Neto: n = %d\n", n);
            }
            printf("Processo Neto: pid = %d - n = %d\n", getpid(), n);
            printf("----------------FIM DO PROCESSO NETO----------------\n");
        }
        else{

            for (int i = 0; i < 1000; i++){
                n+=10;    
                printf("Contagem Filho: n = %d\n", n);
            }
            printf("Processo Filho: pid = %d - n = %d\n", getpid(), n);
            
            printf("----------------FIM DO PROCESSO FILHO----------------\n");
            waitpid(ret_neto, NULL, 0);
        }
    }else{

        for (int i = 0; i < 1000; i++){
            n++;
            printf("Contagem Pai: n = %d\n", n);
        }
        printf("Processo Pai: pid = %d - n = %d\n", getpid(), n);
        printf("----------------FIM DO PROCESSO PAI----------------\n");
        waitpid(ret_filho, NULL, 0);
    }

    return 0;
}



