#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");
        if (file == NULL) {
            fprintf(stderr, "Erro ao abrir o arquivo %s\n", argv[i]);
            continue;
        }

        int atual;
        while ((atual = fgetc(file)) != EOF) {
            putchar(atual);
        }
        
        fclose(file);
    }
    return 0;
}