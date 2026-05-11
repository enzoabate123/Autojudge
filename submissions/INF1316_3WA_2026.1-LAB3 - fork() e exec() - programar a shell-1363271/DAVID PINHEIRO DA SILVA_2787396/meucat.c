#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main (int argc, char* argv[]){

    for (int i = 1; i < argc; i++){
        FILE * file = fopen(argv[i],"r");
        char line[100];

        if (file == NULL) return 1;

        while (fgets(line, sizeof(line),file) != NULL)
        {
            printf("%s",line);
        }

        fclose(file);
        
    }

    printf("\n");
    return 0;
}