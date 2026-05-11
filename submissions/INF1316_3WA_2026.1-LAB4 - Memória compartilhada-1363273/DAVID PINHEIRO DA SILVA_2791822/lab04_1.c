#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main (void){
    int segmento, status, *n;

    //alocação memoria compartilhada
    segmento = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);

    //associa a memoria compartilhada ao processo
    n = (int *) shmat(segmento, 0, 0);
    *n = 1;

    if (*n == -1){
        printf("Falha ao amexar memoria compartilhada");
        return -1;
    }

    if (fork() != 0) {
        /* Parent code */
        if (fork() != 0) {
            if (fork() != 0) {
            } else {
            /* Child 3 code */    
                for(int i = 0; i < 100; i++){    
                    *n+=100;
                    printf("Processo filho 3 , pid=%d, n=%d\n",getpid(),*n);
                }
            }
        } else {
            /* Child 2 code */
            for(int i = 0; i < 100; i++){    
                *n+=10;
                printf("Processo filho 2 , pid=%d, n=%d\n",getpid(),*n);
            }    
        }
        waitpid( -1, &status, 0);
    } else {
        /* Child 1 code */    
        for(int i = 0; i < 100; i++){    
            *n+=1;
            printf("Processo filho 1 , pid=%d, n=%d\n",getpid(),*n);
        }
    }

    //libera memoria compartilhda do processo
    shmdt(&n);
    //libera memoria compartilhada
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}