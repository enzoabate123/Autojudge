#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

extern char **environ;

static int parse_line(char *line, char *args[]) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");

    while (token != NULL && count < (MAX_ARGS - 1)) {
        args[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }

    args[count] = NULL;
    return count;
}

int main(void) {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        printf("minishell$ ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }

        int argc = parse_line(line, args);
        if (argc == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            if (strcmp(args[0], "meuecho") == 0) {
                args[0] = "./meuecho";
            } else if (strcmp(args[0], "meucat") == 0) {
                args[0] = "./meucat";
            } else if (strcmp(args[0], "ls") == 0) {
                args[0] = "/bin/ls";
            }

            execve(args[0], args, environ);
            perror("execve");
            exit(1);
        }

        waitpid(pid, NULL, 0);
    }

    return 0;
}
