#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main() {
    pid_t child1, child2;

    // Criar o primeiro filho
    child1 = fork();
    if (child1 == 0) {
        char *args[] = {"./trabalhador", NULL};
        execvp(args[0], args);
        perror("execvp failed");
        exit(1);
    }

    // Criar segundo filho
    child2 = fork();
    if (child2 == 0) {
        char *args[] = {"./trabalhador", NULL};
        execvp(args[0], args);
        perror("execvp failed");
        exit(1);
    }

    // Dê tempo para que ambos comecem.
    sleep(1);

    // Pare ambos inicialmente
    kill(child1, SIGSTOP);
    kill(child2, SIGSTOP);

    printf("Iniciando o agendamento\n");

    int elapsed = 0;

    while (elapsed < 15) {
        printf("child1 em execução\n");
        kill(child1, SIGCONT);
        sleep(1);
        kill(child1, SIGSTOP);

        elapsed++;
        if (elapsed >= 15) break;

        // Run child2
        printf("child2 em execução\n");
        kill(child2, SIGCONT);
        sleep(1);
        kill(child2, SIGSTOP);

        elapsed++;
    }

    // Kill children
    printf("Terminando children...\n");
    kill(child1, SIGKILL);
    kill(child2, SIGKILL);

    wait(NULL);
    wait(NULL);

    printf("Agendador finalizado.\n");

    return 0;
}