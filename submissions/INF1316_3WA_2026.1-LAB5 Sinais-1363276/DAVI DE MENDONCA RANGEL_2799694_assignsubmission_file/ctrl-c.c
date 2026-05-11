#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#define EVER ;;

void inthandler (int sinal){
    printf(" Você pressionou Ctrl-C (%d)\n", sinal);
}
void quithandler (int sinal){
    puts("terminando o processo\n");
    exit(0);
}

int main (void){

    void (*p)(int);
    p = signal (SIGINT, inthandler);
    printf ("endereco do manipulador anterior %p\n", p);
    p = signal (SIGQUIT, quithandler);
    printf ("endereco do manipulador anterior %p\n", p);
    puts("ctrl-c desabilitado. use ctrl-\\ para terminar");
    for(EVER);
}


