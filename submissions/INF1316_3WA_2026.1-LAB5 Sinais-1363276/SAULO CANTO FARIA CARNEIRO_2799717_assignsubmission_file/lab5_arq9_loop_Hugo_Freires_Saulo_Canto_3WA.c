#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    const char *nome = (argc > 1) ? argv[1] : "SEM_NOME";

    setvbuf(stdout, NULL, _IONBF, 0);

    while (1) {
        printf("Processo %s (PID %d) executando...\n", nome, getpid());
        usleep(250000);
    }

    return 0;
}
