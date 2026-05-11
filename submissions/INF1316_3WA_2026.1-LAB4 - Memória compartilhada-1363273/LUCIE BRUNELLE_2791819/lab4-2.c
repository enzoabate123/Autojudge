#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <stdlib.h>

#define POS 100000

int main(){
    int *v, s;

    s = shmget (IPC_PRIVATE, POS * sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    v = (int *) shmat(s, NULL, 0);

    //inicialização do vetor
    for(int i=0; i < POS; i++){
        v[i]=1;
    }

    //Criaçao do 10 processores
    for (int i = 0; i<10; i++){
        if (fork() == 0){       //filho
            for (int j=0; j<POS; j++){
                v[j] = v[j] * 2 + 2;        //multiplicam por 2 e somam 2 em todas as posições do vetor
            }
            exit(0);
        }
    }

    for (int i=0; i<10; i++){
        wait(NULL);
    }

    //Verificacao
    for (int i = 0; i<POS; i++){
        if (v[i] != v[0]){
            fprintf(stderr, "Error\n");
            return -1;
        }
    }
    printf("Todos elementos têm valores iguais\n");

    // libera a memória compartilhada do processo
    shmdt (v);
    // libera a memória compartilhada
    shmctl (s, IPC_RMID, 0);

    return 0;
}