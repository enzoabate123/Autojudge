#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    pid_t f1, f2;

    f1 = fork();

    if (f1 == 0) {
        execl("./loop", "loop", NULL);
        exit(1);
    }

    f2 = fork();

    if (f2 == 0) {
        execl("./loop", "loop", NULL);
        exit(1);
    }

    // Dá um tempo para os filhos iniciarem
    sleep(1);

    // Pausa ambos inicialmente
    kill(f1, SIGSTOP);
    kill(f2, SIGSTOP);

    printf("Iniciando escalonamento...\n");

    for (int i = 0; i < 15; i++) {
        // Filho 1 executa
        kill(f1, SIGCONT);
        sleep(1);
        kill(f1, SIGSTOP);

        // Filho 2 executa
        kill(f2, SIGCONT);
        sleep(1);
        kill(f2, SIGSTOP);
    }

    printf("Finalizando filhos...\n");

    kill(f1, SIGKILL);
    kill(f2, SIGKILL);

    wait(NULL);
    wait(NULL);

    printf("Encerrado.\n");

    return 0;
}