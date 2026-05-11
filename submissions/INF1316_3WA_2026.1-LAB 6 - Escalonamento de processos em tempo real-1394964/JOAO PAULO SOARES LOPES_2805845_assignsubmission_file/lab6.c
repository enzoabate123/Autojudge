#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>

void child_work(const char *name) {
    while (1) {
        printf("%s executando (PID %d)\n", name, getpid());
        sleep(1);
    }
}

int main() {
    pid_t p1, p2, p3;

    p1 = fork();
    if (p1 == 0) { child_work("P1"); }

    p2 = fork();
    if (p2 == 0) { child_work("P2"); }

    p3 = fork();
    if (p3 == 0) { child_work("P3"); }

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    struct timeval T;
    int last_state = -1; 
    // Estados: 0 = P3 roda (0-5s), 1 = P1 roda (5-25s), 2 = P3 roda (25-45s), 3 = P2 roda (45-60s)

    while (1) {
        gettimeofday(&T, NULL);
        int sec_in_min = T.tv_sec % 60;
        int state;

        if (sec_in_min >= 5 && sec_in_min < 25) {
            state = 1; // P1
        } else if (sec_in_min >= 45 && sec_in_min < 60) {
            state = 3; // P2
        } else {
            state = 0; // P3 (0-5, 25-45)
        }

        if (state != last_state) {
            kill(p1, SIGSTOP);
            kill(p2, SIGSTOP);
            kill(p3, SIGSTOP);

            switch (state) {
                case 0:
                    kill(p3, SIGCONT);
                    printf("[Escalonador] P3 ativo (seg %d do minuto)\n", sec_in_min);
                    break;
                case 1:
                    kill(p1, SIGCONT);
                    printf("[Escalonador] P1 ativo (seg %d do minuto)\n", sec_in_min);
                    break;
                case 3:
                    kill(p2, SIGCONT);
                    printf("[Escalonador] P2 ativo (seg %d do minuto)\n", sec_in_min);
                    break;
            }
            last_state = state;
        }

        usleep(100000);
    }

    return 0;
}