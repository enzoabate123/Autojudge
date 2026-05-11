#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    FILE *arquivo;
    int c;

    if (argc < 2) {
        printf("Digite pelo menos um arquivo\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        arquivo = fopen(argv[i], "r");

        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo %s\n", argv[i]);
            continue;
        }

        while ((c = fgetc(arquivo)) != EOF) {
            putchar(c);
        }

        fclose(arquivo);
    }

    return 0;
}