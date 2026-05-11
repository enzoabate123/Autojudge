#include <stdio.h>
#include <unistd.h>     
#include <sys/types.h>  
#include <sys/wait.h>   
#include <stdlib.h> 


int main(int argc, char* argv[]){
    if (argc < 2) {
        printf("Uso: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("fork failed");
        return 1;
    }
    else if (pid == 0) {
        // processo filho

        // Substitua este processo por "gato"
        execvp("gato", &argv[1]);

        // If exec fails
        perror("execvp failed");
        return 1;
    }
    else {
        // processo pai
        wait(NULL); // espera por filho
    }

    return 0;

}

