#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINHA 1024
#define MAX_ARGS 64

int main() 
{
    char linha[MAX_LINHA];
    char *args[MAX_ARGS];

    while (1) {
        printf("meushell> ");
        if (!fgets(linha, MAX_LINHA, stdin)) break;

        linha[strcspn(linha, "\n")] = '\0';

        int i = 0;
        args[i] = strtok(linha, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            args[++i] = strtok(NULL, " ");
        }

        if (args[0] == NULL) 
        continue; 

        if (strcmp(args[0], "exit") == 0) 
        break;

        pid_t pid = fork();

        if (pid < 0) {
            perror("Erro no fork");
        } else if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("Erro ao executar comando");
            }
            exit(EXIT_FAILURE);
        } else {
            wait(NULL);
        }
    }
    return 0;
}