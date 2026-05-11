#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <arquivo1> <arquivo2> ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *arquivo = fopen(argv[i], "r");
        
        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo: %s\n", argv[i]);
            continue;
        }

        char ch;
        while ((ch = fgetc(arquivo)) != EOF) {
            putchar(ch);
        }
        
        fclose(arquivo);
    }
    return 0;
}