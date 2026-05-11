#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main() {
    int segmento;
    int *v;
    pid_t filhos[10];
    int tam = 10000;
    //int tam = 100000;
    
    segmento = shmget(IPC_PRIVATE, tam * sizeof(int),IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);

    
    v = (int *) shmat(segmento,0, 0);

    
    for (int i = 0; i < tam; i++) {
        v[i] = 1;
    }

    for (int j = 0; j < 10; j++) {
        filhos[j] = fork();

        if (filhos[j] < 0) {
            perror("Erro no fork");
            shmdt(v);
            shmctl(segmento, IPC_RMID, 0);
            exit(1);
        }

        if (filhos[j] == 0) {
            for (int i = 0; i < tam; i++) {
                v[i] = (v[i] * 2) + 2;
            }

            shmdt(v);
            exit(0);
        }
    }

    for (int j = 0; j < 10; j++) {
        waitpid(filhos[j], NULL, 0);
    }

    
    int iguais = 1;
    for (int i = 1; i < tam; i++) {
        if (v[i] != v[0]) {
            iguais = 0;
            break;
        }
    }

    if (iguais) {
        printf("Todas as posicoes ficaram iguais à %d\n", v[0]);
    } else {
        printf("Alguma posicao com valor diferente\n");
    }


    shmdt(v);
    shmctl(segmento, IPC_RMID, 0);
    return 0;
}
