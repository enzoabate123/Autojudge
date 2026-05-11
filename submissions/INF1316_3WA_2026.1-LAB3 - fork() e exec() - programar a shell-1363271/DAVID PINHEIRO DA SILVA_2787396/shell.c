#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>


int main (){
    int status;
    char *args[100];
    char line[100];

    while (1)
    {
        printf("meu_shell> ");
        fgets(line, sizeof(line), stdin);

        int i = 0;
        args[i] = strtok(line, " \n");
        while (args[i] != NULL)
        {
            args[++i] = strtok(NULL, " \n");
        }

        pid_t pid = fork();
        
        if (pid != 0){
            waitpid( -1, &status, 0); 
        }
        else{
            execvp(args[0],args);
        }
    }
    return 0;
}