#include <stdio.h>
#include <signal.h>

void handler(int sinal){
    printf("Recebi SIGKILL\n");
}

int main(){
    signal(SIGKILL, handler);
    while(1);
}