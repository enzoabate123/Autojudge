#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    char *id = "id"; 
    if (argc > 1) {
        id = argv[1];
    }
    printf("Filho %s iniciado. PID: %d\n", id, getpid());
    while(1) {
        printf("Filho %s rodando\n", id);
        fflush(stdout); 
        sleep(1); 
    }
    
    return 0;
}
