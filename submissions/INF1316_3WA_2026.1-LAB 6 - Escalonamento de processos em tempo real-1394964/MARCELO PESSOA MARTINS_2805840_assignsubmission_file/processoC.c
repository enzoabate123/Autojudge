#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(void) {
    printf("ProcessoC iniciado!\n");
    raise(SIGSTOP);
    while(1) {
        printf("ProcessoC rodando!\n");
        fflush(stdout);
        sleep(1);
    }
    return 0;
}