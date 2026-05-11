#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>

int main(void) {
    raise(SIGSTOP);
    while (1)
    {
        printf("blablabla\n");
    }
    return 0;
}