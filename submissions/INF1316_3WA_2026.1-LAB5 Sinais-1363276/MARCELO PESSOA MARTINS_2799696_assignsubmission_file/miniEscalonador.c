#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

int main(int argc, char *argv[]) {
    pid_t filhos[2];
    for (int i = 0; i<2; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            printf("ERRO: erro no fork\n");
            exit(1);
        }
        else if(pid > 0) {
            filhos[i] = pid;
        }
        else {
            execvp(argv[1], argv);
            perror("Erro no execvp");
            exit(1);
        }
    }
    for(int i = 0; i<15; i++) {
        kill(filhos[i%2], SIGCONT);
        sleep(1);
        kill(filhos[i%2], SIGSTOP);
    }
    kill(filhos[0], SIGKILL);
    kill(filhos[1], SIGKILL);

    return 0;
}
