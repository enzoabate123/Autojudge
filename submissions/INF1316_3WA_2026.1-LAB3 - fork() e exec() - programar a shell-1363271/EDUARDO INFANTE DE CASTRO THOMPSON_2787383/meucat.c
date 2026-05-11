#include <stdio.h>

int main(int argc, char *argv[]){
    FILE *f;
    char c;
    for(int i =1; i<argc; i++){
        if (argc < 2) {
            return 1;
        }
        f = fopen(argv[i], "r");
        if (f == NULL) {
            perror("Erro ao abrir arquivo");
            continue;
        }

        while ((c = fgetc(f)) != EOF) {
            putchar(c);
        }

        fclose(f);
    }

    return 0;
}