#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>

#define EVER ;;

static int delay = 0;

void childhandler(int signo)
{
    int status = 0;
    pid_t pid = wait(&status);
    if (pid > 0) {
        if (WIFEXITED(status)) {
            printf("Child %d terminou dentro de %d segundos com exit=%d.\n",
                   pid, delay, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child %d terminou por sinal %d dentro de %d segundos.\n",
                   pid, WTERMSIG(status), delay);
        } else {
            printf("Child %d terminou dentro de %d segundos (status bruto=%d).\n",
                   pid, delay, status);
        }
    }
    exit(0);
}

int main(int argc, char *argv[])
{
    pid_t pid;

    if (argc < 3) {
        fprintf(stderr,
                "Uso:\n"
                "  %s <tempo> a\n"
                "  %s <tempo> b\n"
                "  %s <tempo> exec <programa> [args...]\n",
                argv[0], argv[0], argv[0]);
        return 1;
    }

    signal(SIGCHLD, childhandler);

    if ((pid = fork()) < 0) {
        fprintf(stderr, "Erro ao criar filho\n");
        exit(1);
    }

    if (pid == 0) {
        if (strcmp(argv[2], "a") == 0) {
            for (EVER)
                ;
        } else if (strcmp(argv[2], "b") == 0) {
            sleep(3);
            exit(0);
        } else if (strcmp(argv[2], "exec") == 0) {
            if (argc < 4) {
                fprintf(stderr, "Falta programa para modo exec\n");
                exit(2);
            }
            execvp(argv[3], &argv[3]);
            perror("execvp");
            exit(3);
        } else {
            fprintf(stderr, "Modo invalido: %s\n", argv[2]);
            exit(4);
        }
    } else {
        sscanf(argv[1], "%d", &delay);
        sleep(delay);
        printf("Programa filho excedeu limite de %d segundos! Pai vai matar %d\n",
               delay, pid);
        kill(pid, SIGKILL);
        wait(NULL);
    }

    return 0;
}
