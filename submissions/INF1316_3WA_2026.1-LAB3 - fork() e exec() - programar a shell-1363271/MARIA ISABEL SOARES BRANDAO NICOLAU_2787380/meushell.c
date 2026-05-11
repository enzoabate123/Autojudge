#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


#define MAX_LINE  1024
#define MAX_ARGS  64
#define DELIMITERS " \t\n"

int parse_linha(char *linha, char *argv[]) {
    int argc = 0;
    char *token = strtok(linha, DELIMITERS);
    while (token != NULL && argc < MAX_ARGS - 1) {
        argv[argc++] = token;
        token = strtok(NULL, DELIMITERS);
    }
    argv[argc] = NULL;  
    return argc;
}

void executa_comando(char *argv[]) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("meushell: fork");
        return;
    }

    if (pid == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "meushell: %s: comando nao encontrado\n", argv[0]);
        exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

int main(void) {
    char linha[MAX_LINE];
    char *argv[MAX_ARGS];

    printf("=== meushell ===\n");
    printf("Comandos disponiveis: meuecho, meucat, ls, e outros\n");
    printf("Digite 'exit' ou 'quit' para sair.\n\n");

    while (1) {
        printf("meushell$ ");
        fflush(stdout);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            printf("\n");
            break;
        }

        if (linha[0] == '\n') {
            continue;
        }

        int argc = parse_linha(linha, argv);
        if (argc == 0) {
            continue;
        }

        if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "quit") == 0) {
            printf("Saindo da meushell...\n");
            break;
        }

        executa_comando(argv);
    }

    return 0;
}
