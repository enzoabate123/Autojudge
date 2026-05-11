//Eduardo Infante de Castro Thompson 2310826
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define TRUE 1
#define MAX 100
int main(void){
    char linha[MAX]; 
    char *args[MAX];

    while(TRUE){
        printf("Minha Shell $ ");
        fgets(linha, MAX, stdin);
        linha[strcspn(linha, "\n")] = 0;
        int i = 0;
        args[i] = strtok(linha, " ");
        while (args[i] != NULL) {
            i++;
            args[i] = strtok(NULL, " ");
        }

        if (fork() != 0){
            wait(NULL);
        }
        else{
            execvp(args[0], args);
        }
    }
}