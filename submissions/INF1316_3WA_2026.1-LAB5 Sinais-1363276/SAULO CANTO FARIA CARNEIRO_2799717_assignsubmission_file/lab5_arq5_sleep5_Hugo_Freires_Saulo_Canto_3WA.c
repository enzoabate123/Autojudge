#include <stdio.h>
#include <unistd.h>

int main(void) {
    puts("sleep5: indo dormir por 5 segundos...");
    fflush(stdout);
    sleep(5);
    puts("sleep5: acordei e vou encerrar.");
    return 0;
}
