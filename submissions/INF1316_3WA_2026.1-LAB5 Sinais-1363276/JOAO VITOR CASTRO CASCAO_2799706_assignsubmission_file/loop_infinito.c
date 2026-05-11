 //Executado pelos filhos do escalonador via execvp().
 //Fica em loop eterno, imprimindo  PID


#include <stdio.h>
#include <unistd.h>

#define EVER ;;

int main(void) {
    int contador = 0;
    printf("[loop_infinito] PID=%d iniciado\n", getpid());
    fflush(stdout);

    for(EVER) {
        contador++;
        /* Imprime para mostrar que está vivo */
        printf("[loop_infinito PID=%d] iteracao %d\n", getpid(), contador);
        fflush(stdout);
        usleep(200000); /* 200 ms */
    }

    return 0;
}
