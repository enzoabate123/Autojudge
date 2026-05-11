#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void tratar_sigkill(int sinal) {
    printf("Este texto nunca deve aparecer. SIGKILL recebido: %d\n", sinal);
    fflush(stdout);
}

int main(void) {
    if (signal(SIGKILL, tratar_sigkill) == SIG_ERR) {
        fprintf(stderr, "Falha ao registrar tratador para SIGKILL: %s\n", strerror(errno));
    }

    printf("PID: %d\n", getpid());
    puts("Se fosse possivel capturar SIGKILL, o tratador seria executado.\n"
         "O processo enviara SIGKILL para si mesmo em 2 segundos.");
    fflush(stdout);

    sleep(2);
    kill(getpid(), SIGKILL);

    puts("Este texto tambem nunca deve aparecer.");
    return 0;
}
