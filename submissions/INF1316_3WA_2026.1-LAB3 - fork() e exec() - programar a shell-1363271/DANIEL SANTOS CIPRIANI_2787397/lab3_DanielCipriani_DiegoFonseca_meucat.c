#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    FILE *arquivo;
    int c;

    // caso de erro
    if (argc < 2) {
        fprintf(stderr, "Uso: %s arquivo1 [arquivo2 ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        arquivo = fopen(argv[i], "r");

        if (arquivo == NULL) {
            perror(argv[i]);
            continue;
        }

        while ((c = fgetc(arquivo)) != EOF) {
            putchar(c);
        }
        
        fclose(arquivo);
    }

    return 0;
}