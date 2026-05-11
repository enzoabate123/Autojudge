#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/time.h>

int main(void) {
    char * processos[3] = {
        "./processoA",
        "./processoB",
        "./processoC"
    };

    pid_t pids[3];

    for(int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("ERRO: erro no fork!\n");
            exit(1);
        }
        else if (pid == 0) {
            execlp(processos[i], processos[i], (char *) NULL);
            fprintf(stderr, "Erro ao iniciar o processo %d!\n", i+1);
            exit(1);
        }
        else pids[i] = pid;
    }
    sleep(1);
    struct timeval T1, T2;
    gettimeofday (&T1,NULL);
    while(1) {
        gettimeofday (&T2, NULL);
        long atual = T2.tv_sec - T1.tv_sec;
        if (atual >= 5 && atual < 25) {
            kill(pids[2], SIGSTOP);
            kill(pids[0], SIGCONT);
        }
        else if (atual >= 45 && atual < 60) {
            kill(pids[2], SIGSTOP);
            kill(pids[1], SIGCONT);
        }
        else if (atual >=60) {
            T1 = T2;
        }
        else {
            kill(pids[0], SIGSTOP);
            kill(pids[1], SIGSTOP);
            kill(pids[2], SIGCONT);
        }
    }


    while(wait(NULL) != -1);
    return 0;
}