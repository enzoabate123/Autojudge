#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#define EVER ;;

void handler(int sig) {
    printf("SIGKILL capturado\n");
}

int main() {
    signal(SIGKILL, handler);
    for(EVER);
    return 0;
}