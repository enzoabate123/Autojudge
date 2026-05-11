#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    const char *nome = (argc > 1) ? argv[1] : "FILHO";
    unsigned long tick = 0;

    while (1) {
        printf("%s ativo (pid=%d, tick=%lu)\n", nome, getpid(), tick++);
        fflush(stdout);
        usleep(200000);
    }

    return 0;
}
