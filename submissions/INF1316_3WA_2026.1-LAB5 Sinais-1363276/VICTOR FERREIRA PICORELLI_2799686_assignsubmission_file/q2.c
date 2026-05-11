#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

void handler(int sinal)
{
    printf("Recebi sinal %d\n", sinal);
}

int main()
{
    signal(SIGKILL, handler);

    printf("PID: %d\n", getpid());
    printf("Tente matar com: kill -9 %d\n", getpid());

    while (1)
        ;

    return 0;
}