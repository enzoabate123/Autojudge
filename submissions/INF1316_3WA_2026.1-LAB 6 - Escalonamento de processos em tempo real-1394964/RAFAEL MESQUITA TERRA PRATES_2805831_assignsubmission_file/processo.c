/* processo.c
 * Processo filho do escalonador real-time (lab6).
 * Recebe o numero do processo como argumento (1, 2 ou 3).
 * Executa em loop imprimindo seu ID e o segundo atual no minuto.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define EVER ;;

int main(int argc, char *argv[])
{
    int id;
    struct timeval T;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <id>\n", argv[0]);
        exit(1);
    }

    id = atoi(argv[1]);
    printf("P%d (PID %d) iniciado.\n", id, getpid());
    fflush(stdout);

    for(EVER) {
        gettimeofday(&T, NULL);
        printf("P%d (PID %d) executando... [seg_no_minuto=%ld]\n",
               id, getpid(), T.tv_sec % 60);
        fflush(stdout);
        sleep(1);
    }

    return 0;
}
