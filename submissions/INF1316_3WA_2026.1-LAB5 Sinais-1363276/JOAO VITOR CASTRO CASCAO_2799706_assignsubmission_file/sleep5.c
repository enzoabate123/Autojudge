 // Dorme 5 segundos e termina
#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("sleep5 (PID %d): dormindo 5 segundos...\n", getpid());
    sleep(5);
    printf("sleep5: acordei!\n");
    return 0;
}
