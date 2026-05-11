 //Dorme 15 segundos e termina
#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("sleep15 (PID %d): dormindo 15 segundos...\n", getpid());
    sleep(15);
    printf("sleep15: acordei!\n");
    return 0;
}
