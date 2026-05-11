#include <stdio.h>
#include <stdlib.h>

void exibir_arquivo(char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        fprintf(stderr, "meucat: %s: Arquivo não encontrado\n", nome_arquivo);
        return;
    }

    char ch;
    while ((ch = fgetc(arquivo)) != EOF) {
        putchar(ch);
    }
    fclose(arquivo);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s arquivo1 arquivo2 ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        exibir_arquivo(argv[i]);
    }
    return 0;
}