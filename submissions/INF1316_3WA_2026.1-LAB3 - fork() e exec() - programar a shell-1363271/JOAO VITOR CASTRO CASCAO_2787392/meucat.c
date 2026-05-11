#include <stdio.h>
#include <stdlib.h>
 
void exibir_arquivo(const char *nome_arquivo) {
    FILE *fp;
    int c;
 
    fp = fopen(nome_arquivo, "r");
 
    if (fp == NULL) {
        /* Em caso de erro, exibe mensagem no stderr (como o cat real faz) */
        fprintf(stderr, "meucat: %s: Arquivo não encontrado ou sem permissão de leitura\n", nome_arquivo);
        return;
    }
 
    /* Lê e exibe caractere por caractere até o fim do arquivo */
    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
    }
 
    fclose(fp);
}
 
int main(int argc, char *argv[]) {
    /* Verifica se pelo menos um arquivo foi passado como argumento */
    if (argc < 2) {
        fprintf(stderr, "Uso: %s arquivo1 [arquivo2 ...]\n", argv[0]);
        return 1;
    }
 
    /* Percorre cada arquivo passado como argumento e exibe seu conteúdo */
    for (int i = 1; i < argc; i++) {
        exibir_arquivo(argv[i]);
    }
 
    return 0;
}