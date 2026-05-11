#include <sys/shm.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#define TAMANHO 10000
int main()
{
    int segmento = shmget(IPC_PRIVATE, sizeof(int)*TAMANHO, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    int* vetor_compartilhado = (int*) shmat(segmento, 0, 0);
    
    if(vetor_compartilhado == (int*) -1){
        printf("Erro ao anexar a memória");
        exit(1);
    }
    
    for(int i = 0; i<TAMANHO; i++){
        vetor_compartilhado[i] = 1;
    }
    int p;
    
    for(p = 0; p < 10; p++){
        
        if( fork() == 0){
            
            for(int i = 0;i<TAMANHO;i++){
                vetor_compartilhado[i] =  vetor_compartilhado[i]*2 + 2;
                
                printf("No processo: %d, o valor do espaço é: %d\n\n", p, vetor_compartilhado[i]);
            }
            exit(0);
        }
        
        
    }
    
    for(int i = 0; i<10; i++){
        wait(NULL);
    }
    
    int ehIgual = 1;
    
    for(int i = 1; i<TAMANHO; i++){
        if(vetor_compartilhado[i]!=vetor_compartilhado[0]){
            ehIgual=0;
        }
            
    }
    
    
    if(ehIgual){
        printf("Todos os espaços são iguais");
    }else{
        printf("nem todos os espaços são iguais");
    }
    
    
    shmdt(vetor_compartilhado);
    shmctl (segmento, IPC_RMID, 0);
    return 0;
}