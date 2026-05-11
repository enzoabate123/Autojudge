#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

int main() {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        printf("myshell> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0) {
            continue;
        }

        if (strcmp(line, "exit") == 0) {
            break;
        }

        int i = 0;
        char *token = strtok(line, " ");
        while (token != NULL && i < MAX_ARGS - 1) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            if (strcmp(args[0], "meuecho") == 0 || strcmp(args[0], "meucat") == 0) {
                char path[MAX_LINE];
                snprintf(path, sizeof(path), "./%s", args[0]);
                execvp(path, args);
                perror("execvp");
                exit(1);
            } else {
                execvp(args[0], args);
                perror("execvp");
                exit(1);
            }
        } else {
            wait(NULL);
        }
    }

    return 0;
}