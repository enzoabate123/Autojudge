#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

#define EVER ;;

int a = 1;

void trata_alarme(int sig) {
    a = 0;
}

int main (int argc, char *argv[]){
    pid_t pid_filho1, pid_filho2;
    
    pid_filho1 = fork();
    
    if (pid_filho1 < 0){
        printf("erro\n");
        exit(1);
    }
    else if (pid_filho1 == 0){
        execvp(argv[1], &argv[1]);
        for(EVER){
        }
        exit(0);
    }

    pid_filho2=fork();

    if(pid_filho2 < 0){
        printf("erro\n");
        exit(1);
    }
    else if(pid_filho2 == 0){
        execvp(argv[1], &argv[1]);
        for (EVER){
        }
        exit(0);
    }
    // waitpid(pid_filho1, NULL, 0);
    // waitpid(pid_filho2, NULL, 0);
    signal(SIGALRM, trata_alarme);
    alarm(15);
    while (a){

        kill(pid_filho1, SIGCONT);
        printf("filho 1 rodando: %d\n", pid_filho1);
        sleep(1);
        kill(pid_filho1, SIGSTOP);
        printf("filho 1 parado: %d\n", pid_filho1);

        kill(pid_filho2, SIGCONT);
        printf("filho 2 rodando: %d\n", pid_filho2);
        sleep(1);
        kill(pid_filho2, SIGSTOP);
        printf("filho 2 parado: %d\n", pid_filho2);
    }

    kill(pid_filho1, SIGKILL);
    kill(pid_filho2, SIGKILL);
    printf("filhos mortos e pai saindo\n");
    return 0;
}