#include <stdio.h>
#include <signal.h>

void handler(int s) { printf("Peguei o sinal %d\n", s); }

int main() {
    if (signal(SIGKILL, handler) == SIG_ERR) {
        perror("Nao foi possivel capturar SIGKILL");
    }
    while(1);
    return 0;
}