#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINHA 1024
#define MAX_ARGS 100

int main() {
    char linha[MAX_LINHA];
    char *args[MAX_ARGS];

    while (1) {
        printf("$ ");

        if (fgets(linha, sizeof(linha), stdin) == NULL) break;

        linha[strcspn(linha, "\n")] = 0;

        if (strlen(linha) == 0) continue; 

        if (strcmp(linha, "sair") == 0) break;

        int i = 0;
        args[i] = strtok(linha, " ");
        while (args[i] != NULL) {
            i++;
            args[i] = strtok(NULL, " ");
        }

        // Criação do filho
        pid_t pid = fork();

        if (pid < 0) {
            fprintf(stderr, "Erro no fork()\n");
        } 
        else if (pid == 0) {
            // PROCESSO FILHO
            if (execvp(args[0], args) < 0) {
                printf("Comando nao encontrado: %s\n", args[0]);
                exit(1);
            }
        } 
        else {
            // PROCESSO PAI espera 
            wait(NULL);
        }
    }

    return 0;
}