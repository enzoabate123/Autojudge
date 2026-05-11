#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main() {
    pid_t filho1, filho2;

    filho1 = fork();

    if (filho1 == 0) {
        char *args[] = {"./loop", NULL};
        execvp(args[0], args);
    }

    filho2 = fork();

    if (filho2 == 0) {
        char *args[] = {"./loop", NULL};
        execvp(args[0], args);
    }

    sleep(1);

    kill(filho1, SIGSTOP);
    kill(filho2, SIGSTOP);

    int tempo = 0;

    while (tempo < 15) {
        kill(filho1, SIGCONT);
        sleep(1);
        kill(filho1, SIGSTOP);

        kill(filho2, SIGCONT);
        sleep(1);
        kill(filho2, SIGSTOP);

        tempo += 2;
    }

    kill(filho1, SIGKILL);
    kill(filho2, SIGKILL);

    wait(NULL);
    wait(NULL);

    printf("Pai terminou e matou os filhos\n");

    return 0;
}