#include <stdio.h>
 
int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        /* Exibe o argumento */
        printf("%s", argv[i]);
 
        /* Adiciona espaço entre os argumentos, mas não após o último */
        if (i < argc - 1) {
            printf(" ");
        }
    }
     printf("\n");
 
    return 0;
}