#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>

int main() {
    pid_t p1, p2, p3;
    struct timeval T;
    long s;
    int atual = 0;
    int proximo;

    p1 = fork();
    if (p1 == 0) {
        printf("P1 criado pid=%d\n", getpid());
        raise(SIGSTOP);
        while (1) {
            gettimeofday(&T, NULL);
            printf("P1 executando no segundo %ld\n", T.tv_sec % 60);
        }
    }

    p2 = fork();
    if (p2 == 0) {
        printf("P2 criado pid=%d\n", getpid());
        raise(SIGSTOP);
        while (1) {
            gettimeofday(&T, NULL);
            printf("P2 executando no segundo %ld\n", T.tv_sec % 60);
        }
    }

    p3 = fork();
    if (p3 == 0) {
        printf("P3 criado pid=%d\n", getpid());
        raise(SIGSTOP);
        while (1) {
            gettimeofday(&T, NULL);
            printf("P3 executando no segundo %ld\n", T.tv_sec % 60);
        }
    }

    printf("Escalonador iniciado\n");
    printf("P1=%d P2=%d P3=%d\n", p1, p2, p3);

    while (1) {
        gettimeofday(&T, NULL);
        s = T.tv_sec % 60;

        if (s >= 5 && s < 25)
            proximo = 1;
        else if (s >= 45 && s < 60)
            proximo = 2;
        else
            proximo = 3;

        if (proximo != atual) {
            if (atual == 1) kill(p1, SIGSTOP);
            if (atual == 2) kill(p2, SIGSTOP);
            if (atual == 3) kill(p3, SIGSTOP);

            if (proximo == 1) kill(p1, SIGCONT);
            if (proximo == 2) kill(p2, SIGCONT);
            if (proximo == 3) kill(p3, SIGCONT);

            atual = proximo;
            printf("Segundo %ld: executando P%d\n", s, atual);
        }

        sleep(1);
    }

    return 0;
}