#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(void) {
    printf("ProcessoB iniciado!\n");
    raise(SIGSTOP);
    while(1) {
        printf("ProcessoB rodando!\n");
        fflush(stdout);
        sleep(1);
    }
    return 0;
}