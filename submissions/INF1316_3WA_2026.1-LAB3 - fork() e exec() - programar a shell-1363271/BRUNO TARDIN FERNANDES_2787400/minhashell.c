#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_ARGS 64
#define MAX_LINE 1024

int main(void)
{
    char line[MAX_LINE];
    char *args[MAX_ARGS];
    int status;

    while (1) {
        printf("$ ");
        if (!fgets(line, sizeof(line), stdin))
            break;

        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0)
            continue;

        int i = 0;
        char *tok = strtok(line, " ");
        while (tok && i < MAX_ARGS - 1) {
            args[i++] = tok;
            tok = strtok(NULL, " ");
        }
        args[i] = NULL;

        if (fork() != 0) {
            waitpid(-1, &status, 0);
        } else {
            execvp(args[0], args);

            if (errno == ENOENT && !strchr(args[0], '/')) {
                char local_cmd[MAX_LINE];
                if (snprintf(local_cmd, sizeof(local_cmd), "./%s", args[0]) < (int)sizeof(local_cmd)) {
                    execv(local_cmd, args);
                }
            }

            perror(args[0]);
            exit(1);
        }
    }

    return 0;
}
