#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    char input[1024];
    char *args[255];

    while (1) {
        printf("minhashell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) break;

        input[strcspn(input, "\n")] = 0;

        int i = 0;
        char *fatia = strtok(input, " ");
        
        while (fatia != NULL) {
            args[i] = fatia;
            i++;
            fatia = strtok(NULL, " ");
        }
        args[i] = NULL; 

        if (args[0] == NULL) {
            continue;
        }

        pid_t pid = fork();

        if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("Error");
            }
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            wait(NULL);
        } else
            perror("Fork Error");
    }
    return 0;
}