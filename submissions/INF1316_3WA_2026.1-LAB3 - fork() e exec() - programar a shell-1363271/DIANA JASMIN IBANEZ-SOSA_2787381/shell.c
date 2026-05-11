#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX 100

int main() {
    char input[MAX];
    char *args[MAX];

    while (1) {
        printf("$ ");
        fgets(input, MAX, stdin);

        // remover nova linha
        input[strcspn(input, "\n")] = 0;

        // exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // separa por espaço
        int i = 0;
        char *token = strtok(input, " ");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid_t pid = fork();

        if (pid == 0) {
            //  child executes command
            execvp(args[0], args);

            // se o exec falha
            printf("Comando não encontrado\n");
            exit(1);
        } else {
            //  pai espera
            wait(NULL);
        }
    }

    return 0;
}