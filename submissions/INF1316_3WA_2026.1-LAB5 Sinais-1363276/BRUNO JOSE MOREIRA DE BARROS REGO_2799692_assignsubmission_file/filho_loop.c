/* filho_loop.c - programa com loop eterno para ser executado pelos filhos */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    unsigned long long contador = 0;

    while (1)
    {
        contador++;
        if (contador % 100000000 == 0)
        {
            printf("[Processo %d] contador = %llu\n", getpid(), contador);
        }
    }

    return 0;
}
