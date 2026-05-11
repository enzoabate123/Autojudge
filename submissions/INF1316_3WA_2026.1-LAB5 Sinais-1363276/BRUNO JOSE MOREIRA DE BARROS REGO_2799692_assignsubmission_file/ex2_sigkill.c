/* Exercício 2 - Tentativa de interceptar SIGKILL */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

#define EVER ;;

void killHandler(int sinal);

int main(void)
{
    void (*ret)(int);

    printf("PID deste processo: %d\n", getpid());

    /* Tentativa de capturar SIGKILL */
    ret = signal(SIGKILL, killHandler);

    if (ret == SIG_ERR)
    {
        perror("Erro ao tentar capturar SIGKILL");
        printf("NAO e possivel interceptar SIGKILL!\n");
    }
    else
    {
        printf("SIGKILL capturado com sucesso (isso nunca deveria acontecer)\n");
    }

    /* Tentativa de ignorar SIGKILL */
    ret = signal(SIGKILL, SIG_IGN);

    if (ret == SIG_ERR)
    {
        perror("Erro ao tentar ignorar SIGKILL");
        printf("NAO e possivel ignorar SIGKILL!\n");
    }
    else
    {
        printf("SIGKILL ignorado com sucesso (isso nunca deveria acontecer)\n");
    }

    printf("\nPrograma continua rodando. Use 'kill -9 %d' para matar.\n", getpid());
    for (EVER);

    return 0;
}

void killHandler(int sinal)
{
    printf("Handler de SIGKILL chamado (sinal %d) - isso nunca acontece\n", sinal);
}
