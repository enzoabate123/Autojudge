#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <string.h>
#define TAM 100000

int main (void){
    int segmento, status, v[TAM];

    for (int l = 0; l < TAM; l++){
        v[l] = 1;
    }

    //alocação memoria compartilhada
    segmento = shmget(IPC_PRIVATE, sizeof(v), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);

    //associa a memoria compartilhada ao processo
    int * v_comp = (int*) shmat(segmento, 0, 0);

    memcpy(v_comp,v, sizeof(v));

    if (*v_comp == -1){
        printf("Falha ao amexar memoria compartilhada");
        return -1;
    }

    for (int i = 0; i<10;i++){
        pid_t pid = fork();

        if (pid ==0){
            for(int j = 0; j < TAM; j++){
                v_comp[j] *= 2;
                v_comp[j] += 2;
            }
            exit(0);
        }
    }

    for (int i = 0; i<10; i++){
        waitpid(-1, &status,0);
    }

    int value = v_comp[0];
    for (int k = 0; k < TAM; k++){
        if (v_comp[k] != value){
            printf("Valor %d difere de %d: v[%d]=%d\n",k,value,k,v_comp[k]);
            if(k< TAM-1){
                printf("v[%d]=%d\n",k+1,v_comp[k+1]);
            }
            break;
        }
        printf("v[%d] = %d\n",k,v_comp[k]);
    }

    //libera memoria compartilhda do processo
    shmdt(v_comp);
    //libera memoria compartilhada
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}