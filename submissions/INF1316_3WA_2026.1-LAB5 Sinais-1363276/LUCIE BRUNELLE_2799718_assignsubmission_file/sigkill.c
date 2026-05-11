#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

#define EVER ;;

void killHandler(int sinal);

int main (void){
    void (*p)(int);// ponteiro para função que recebe int como parâmetro
    p = signal(SIGKILL, killHandler);

    for(EVER);
}

void killHandler(int sinal){
    printf("sigkill interceptedo");
}