#include <stdio.h>
#include <unistd.h>

int main(void) {
    puts("sleep15: indo dormir por 15 segundos...");
    fflush(stdout);
    sleep(15);
    puts("sleep15: acordei e vou encerrar.");
    return 0;
}
