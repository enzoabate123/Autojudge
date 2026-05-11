#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/stat.h>


int main() {
    struct timeval tv;
    pid_t pids[] = {0,0,0};
    int status;

    gettimeofday(&tv, NULL);  
    int initial_sec = tv.tv_sec;

    for (int i = 0; i<3; i++){
            pid_t pid = fork();

            if (pid == 0){
                int sec = 0;
                while (1)
                {
                    printf("Rodando processo filho %d: %d segundos\n", i+1, ++sec);
                    sleep(1);
                }
            }
            else{
                pids[i] = pid;
                kill(pid,SIGSTOP);
            }
        }

    while (1)
    {
        gettimeofday(&tv, NULL);

        int current = (tv.tv_sec - initial_sec) % 60;

        if (current >= 5 && current < 25){
            kill(pids[1],SIGSTOP);
            kill(pids[2],SIGSTOP);

            kill(pids[0], SIGCONT);
        }
        else if (current >= 45 && current < 60){
            kill(pids[0],SIGSTOP);
            kill(pids[2],SIGSTOP);

            kill(pids[1], SIGCONT);
        }
        else{
            kill(pids[0],SIGSTOP);
            kill(pids[1],SIGSTOP);

            kill(pids[2], SIGCONT);
        }

        sleep(1);
    }
    
    return 0;
}