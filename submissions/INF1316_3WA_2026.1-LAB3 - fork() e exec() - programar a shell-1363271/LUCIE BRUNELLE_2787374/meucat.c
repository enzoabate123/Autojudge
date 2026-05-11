/*cat code*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

int main (int argc, char * argv[]){

    char buffer[1024];
    int n;

    for (int i = 1; i < argc; i++) {
        FILE * f = fopen(argv[i], "r");

        if (f == NULL) {
            perror(argv[i]); 
            continue;
        }

        while ((n = fread(buffer, 1, sizeof(buffer), f)) > 0) {
            fwrite(buffer, 1, n, stdout);
        }
        fclose(f);
    }
    return 0;

}