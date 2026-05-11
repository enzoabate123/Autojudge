#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

void handler(int s) {
    printf("Handler chamado para sinal %d\n", s);
    fflush(stdout);
}

int main(void) {
    if (signal(SIGKILL, handler) == SIG_ERR) {
        printf("Falha ao instalar handler de SIGKILL: errno=%d (%s)\n", errno, strerror(errno));
    } else {
        puts("Handler de SIGKILL instalado (inesperado)");
    }

    printf("PID=%d\n", getpid());
    fflush(stdout);

    while (1) {
        sleep(1);
    }

    return 0;
}
