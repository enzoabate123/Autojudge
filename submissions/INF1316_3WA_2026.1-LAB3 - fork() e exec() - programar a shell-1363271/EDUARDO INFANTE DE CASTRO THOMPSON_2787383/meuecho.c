#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1

int main(int argc, char* argv[]){
    for(int i = 1; i< argc; i++){
        printf("%s",argv[i]);
        if (i < argc - 1) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}