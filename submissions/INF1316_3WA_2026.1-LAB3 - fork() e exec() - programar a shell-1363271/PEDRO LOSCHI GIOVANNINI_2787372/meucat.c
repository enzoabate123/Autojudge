#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    FILE *fp;
    char c;
    int i;

    if (argc < 2) {
        printf("uso: meucat arquivo\n");
        return 1;
    }

    for (i = 1; i < argc; i++) {
        fp = fopen(argv[i], "r");

        if (fp == NULL) {
            printf("erro ao abrir arquivo %s\n", argv[i]);
            continue;
        }

        while ((c = fgetc(fp)) != EOF) {
            printf("%c", c);
        }

        fclose(fp);
    }

    return 0;
}