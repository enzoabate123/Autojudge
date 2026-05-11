#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main() {
    pid_t filho1, filho2;

    if ((filho1 = fork()) == 0) {
        char *args[] = {"./loop_inf", NULL};
        execvp(args[0], args);
    }
    if ((filho2 = fork()) == 0) {
        char *args[] = {"./loop_inf", NULL};
        execvp(args[0], args);
    }

    // Garante que ambos comecem suspensos
    kill(filho1, SIGSTOP);
    kill(filho2, SIGSTOP);

    for (int i = 0; i < 15; i++) {
        if (i % 2 == 0) {
            kill(filho1, SIGCONT);
            sleep(1);
            kill(filho1, SIGSTOP);
        } else {
            kill(filho2, SIGCONT);
            sleep(1);
            kill(filho2, SIGSTOP);
        }
    }

    kill(filho1, SIGKILL);
    kill(filho2, SIGKILL);
    wait(NULL);
    wait(NULL);
    return 0;
}