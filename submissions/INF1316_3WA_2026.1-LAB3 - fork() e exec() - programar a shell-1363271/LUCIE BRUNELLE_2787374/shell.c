#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main (){
    char argv[64][256];
    char *pts[64];
    int argc;

    while (1) {
        
        argc = 0;
        while (fscanf(stdin, "%s", argv[argc])==1){ //leitura os argumentos
            argc++;
            if (getchar() == '\n'){
                break;
            }
        }

        if (argc==0){
            continue;
        }

        for (int i = 0; i < argc; i++){
            pts[i] = argv[i];
        }
        pts[argc] = NULL;

        //processo filho
        if (fork() == 0) {
            execvp(pts[0], pts);
            perror("Error");
            exit(EXIT_FAILURE);
        }

        // espera o processo filho terminar
        wait(NULL);
    }
    return 0;
}
