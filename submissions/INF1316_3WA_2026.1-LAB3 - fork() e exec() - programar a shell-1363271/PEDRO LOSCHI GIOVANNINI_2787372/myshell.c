#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char linha[100];
    char *args[10];
    char *token;
    pid_t pid;
    int status;
    int i;

    while (1) {
        printf("myshell> ");
        fgets(linha, 100, stdin);

        linha[strlen(linha) - 1] = '\0';

        if (strcmp(linha, "exit") == 0) {
            break;
        }

        i = 0;
        token = strtok(linha, " ");

        while (token != NULL) {
            args[i] = token;
            i++;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid = fork();

        if (pid < 0) {
            printf("erro no fork\n");
            exit(1);
        }

        if (pid == 0) {
            if (strcmp(args[0], "meuecho") == 0) {
                execv("./meuecho", args);
            }
            else if (strcmp(args[0], "meucat") == 0) {
                execv("./meucat", args);
            }
            else if (strcmp(args[0], "ls") == 0) {
                execvp("ls", args);
            }

            printf("comando invalido\n");
            exit(1);
        }
        else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}