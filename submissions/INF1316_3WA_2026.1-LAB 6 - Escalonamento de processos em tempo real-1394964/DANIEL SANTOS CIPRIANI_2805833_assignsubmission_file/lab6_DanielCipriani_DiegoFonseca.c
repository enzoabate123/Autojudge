#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

void processo_filho(const char *nome) {
    struct timeval tempo;

    while (1) {
        gettimeofday(&tempo, NULL);
        printf("%s executando... pid=%d | tempo.tv_sec=%ld\n",
               nome, getpid(), (long) tempo.tv_sec);
        fflush(stdout);
        sleep(1);
    }
}

void parar_todos(pid_t p1, pid_t p2, pid_t p3) {
    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);
}

int main() {
    pid_t p1, p2, p3;
    struct timeval T;
    long agora, prox_minuto;
    int restante;

    p1 = fork();
    if (p1 < 0) {
        perror("fork p1");
        exit(1);
    }
    if (p1 == 0) {
        raise(SIGSTOP);
        processo_filho("P1");
        exit(0);
    }

    p2 = fork();
    if (p2 < 0) {
        perror("fork p2");
        exit(1);
    }
    if (p2 == 0) {
        raise(SIGSTOP);
        processo_filho("P2");
        exit(0);
    }

    p3 = fork();
    if (p3 < 0) {
        perror("fork p3");
        exit(1);
    }
    if (p3 == 0) {
        raise(SIGSTOP);
        processo_filho("P3");
        exit(0);
    }

    printf("Pai: p1=%d, p2=%d, p3=%d\n", p1, p2, p3);
    fflush(stdout);

    while (1) {
        gettimeofday(&T, NULL);
        agora = T.tv_sec;
        prox_minuto = ((agora / 60) + 1) * 60;
        restante = (int)(prox_minuto - agora);

        printf("Pai: agora=%ld | esperando %d segundos ate o proximo minuto cheio\n",
               agora, restante);
        fflush(stdout);

        sleep(restante);

        printf("\n=== Novo minuto iniciado ===\n");
        fflush(stdout);

        parar_todos(p1, p2, p3);

        sleep(5);

        kill(p1, SIGCONT);
        sleep(20);
        kill(p1, SIGSTOP);

        kill(p3, SIGCONT);
        sleep(20);
        kill(p3, SIGSTOP);

        kill(p2, SIGCONT);
        sleep(15);
        kill(p2, SIGSTOP);
    }

    return 0;
}