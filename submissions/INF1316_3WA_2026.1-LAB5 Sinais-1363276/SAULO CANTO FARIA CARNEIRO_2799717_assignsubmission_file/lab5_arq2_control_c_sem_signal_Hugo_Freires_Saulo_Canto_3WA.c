#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("PID: %d\n", getpid());
    puts("Sem signal(): Ctrl-C e Ctrl-\\ usam o comportamento padrao do sistema.\n");
    fflush(stdout);

    while (1) {
        pause();
    }

    return 0;
}
