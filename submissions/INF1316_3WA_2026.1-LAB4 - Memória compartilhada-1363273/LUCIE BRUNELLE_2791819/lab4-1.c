#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <stdlib.h>

int main(){
    int s, *n;
    pid_t pid_f1, pid_f2, pid_f3;

    // aloca a memória compartilhada
    s = shmget (IPC_PRIVATE, sizeof (int), IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    // associa a memória compartilhada ao processo
    n = (int *) shmat (s, 0, 0); // comparar o retorno com -1
    *n = 8752;

    pid_f1 = fork();
    if (pid_f1 == 0){
        for (int i=0; i<1000; i++){
            *n+=1;
        }
        printf("processo filho1, pid=%d, n=%d\n", getpid(), *n);
        exit(0);
    }

    pid_f2 = fork();
    if(pid_f2 == 0){
        //dentro do processo filho
        for(int i = 0; i<1000; i++){
            *n+= 10;
        }
        printf("processo filho2, pid=%d, n=%d \n", getpid(), *n);
        exit(0);
    }

    pid_f3 = fork();
    if(pid_f3 == 0){
        //dentro do processo filho
        for(int i = 0; i<1000; i++){
            *n+= 100;
        }
        printf("processo filho2, pid=%d, n=%d \n", getpid(), *n);
        exit(0);
    }

    waitpid(pid_f1, NULL, 0);
    waitpid(pid_f2, NULL, 0);
    waitpid(pid_f3, NULL, 0);
    
    // libera a memória compartilhada do processo
    shmdt (n);
    // libera a memória compartilhada
    shmctl (s, IPC_RMID, 0);

    return 0;
}