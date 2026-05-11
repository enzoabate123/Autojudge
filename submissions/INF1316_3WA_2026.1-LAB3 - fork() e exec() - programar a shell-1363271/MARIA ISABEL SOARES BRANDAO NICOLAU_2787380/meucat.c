

#include <stdio.h>
#include <stdlib.h>

int exibe_arquivo(const char *nome) {
    FILE *fp = fopen(nome, "r");
    if (fp == NULL) {
        fprintf(stderr, "meucat: %s: Nao foi possivel abrir o arquivo\n", nome);
        return 1;
    }

    int c;
    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
    }

    fclose(fp);
    return 0;
}

void le_stdin(void) {
    int c;
    while ((c = fgetc(stdin)) != EOF) {
        putchar(c);
    }
}

int main(int argc, char *argv[]) {
    int status = 0;

    if (argc == 1) {
        le_stdin();
    } else {
        for (int i = 1; i < argc; i++) {
            status |= exibe_arquivo(argv[i]);
        }
    }

    return status;
}
