#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(void) {
    printf("ProcessoA iniciado!\n");
    raise(SIGSTOP);
    while(1) {
        printf("ProcessoA rodando!\n");
        fflush(stdout);
        sleep(1);
    }
    return 0;
}