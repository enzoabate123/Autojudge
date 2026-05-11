#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/time.h>

#define EVER ;;

int main (){
    struct timeval tv;
    long final_sec;

    pid_t pid_p1, pid_p2, pid_p3;
    
    pid_p1 = fork();
    
    if (pid_p1 < 0){
        printf("erro\n");
        exit(1);
    }
    else if (pid_p1 == 0){
        for(EVER)
        exit(0);
    }

    pid_p2=fork();

    if(pid_p2 < 0){
        printf("erro\n");
        exit(1);
    }
    else if(pid_p2 == 0){
        for(EVER)
        exit(0);
    }

    pid_p3=fork();

    if(pid_p3 < 0){
        printf("erro\n");
        exit(1);
    }
    else if(pid_p3 == 0){
        for(EVER)
        exit(0);
    }
    for (EVER){
        kill(pid_p3, SIGCONT);
        printf("P3 rodando por 5 segundos: %d\n", pid_p3);
        // sleep(5);
        gettimeofday(&tv, NULL);
        printf("segundos iniciais: %ld\n", tv.tv_sec);
        final_sec = tv.tv_sec + 5;
        while (tv.tv_sec != final_sec){
            gettimeofday(&tv, NULL);
        }
        printf("segundos finais: %ld\n", tv.tv_sec);
        kill(pid_p3, SIGSTOP);
        printf("P3 parado depois de 5 segundos: %d\n", pid_p3);

        

        kill(pid_p1, SIGCONT);
        printf("P1 rodando por 20 segundos: %d\n", pid_p1);
        // sleep(20);
        gettimeofday(&tv, NULL);
        printf("segundos iniciais: %ld\n", tv.tv_sec);
        final_sec = tv.tv_sec + 20;
        while (tv.tv_sec != final_sec){
            gettimeofday(&tv, NULL);
        }
        printf("segundos finais: %ld\n", tv.tv_sec);
        kill(pid_p1, SIGSTOP);
        printf("P1 parado depois de 20 segundos: %d\n", pid_p1);



        kill(pid_p3, SIGCONT);
        printf("P3 rodando por 20 segundos: %d\n", pid_p3);
        // sleep(20);
        gettimeofday(&tv, NULL);
        printf("segundos iniciais: %ld\n", tv.tv_sec);
        final_sec = tv.tv_sec + 20;
        while (tv.tv_sec != final_sec){
            gettimeofday(&tv, NULL);
        }
        printf("segundos finais: %ld\n", tv.tv_sec);
        kill(pid_p3, SIGSTOP);
        printf("P3 parado depois de 20 segundos: %d\n", pid_p3);




        kill(pid_p2, SIGCONT);
        printf("P2 rodando por 15 segundos: %d\n", pid_p2);
        // sleep(15);
        gettimeofday(&tv, NULL);
        printf("segundos iniciais: %ld\n", tv.tv_sec);
        final_sec = tv.tv_sec + 15;
        while (tv.tv_sec != final_sec){
            gettimeofday(&tv, NULL);
        }
        printf("segundos finais: %ld\n", tv.tv_sec);
        kill(pid_p2, SIGSTOP);
        printf("P2 parado depois de 15 segundos: %d\n", pid_p2);
    }
    return 0;
}