#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

/*Use sinais para iniciar/continuar e interromper a execução dos processo (SIGCONT e SIGSTOP), 
use a chamada gettimeofday (&T,NULL) onde T é do tipo struct timeval, cujo campo tv_sec contém,
o número de segundos transcorridos desde 1/1/1970*/

int main(){
    pid_t p1, p2, p3;
    struct timeval t;
    int seg;

    p1 = fork();
    if (p1 == 0){
        while(1){
            pause();
        }
    }

    p2 = fork();
    if (p2 == 0){
        while(1){
            pause();
        }
    }

    p3 = fork();
    if (p3 == 0){
        while(1){
            pause();
        }
    }

    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    while(1){
        gettimeofday(&t, NULL);
        seg = t.tv_sec % 60;

        printf("Tempo : %ds \n", seg);

        // P1 inicia após 5 segundos (do início do minuto cheio) e executa por 20 segundos
        if (seg>=5 && seg<=25){
            printf("P1 executa\n");
            kill(p1, SIGCONT);
            kill(p2, SIGSTOP);
            kill(p3, SIGSTOP);
        }
        
        // P2 inicia após 45 segundos (do minuto cheio) e executa durante 15 segundos
        else if (seg>=45 && seg <= 60){
            printf("P2 executa\n");
            kill(p1, SIGSTOP);
            kill(p2, SIGCONT);
            kill(p3, SIGSTOP);
        }

        // P3 executa quando nem P1 e nem P2 executam
        else{
            printf("P3 executa\n");
            kill(p1, SIGSTOP);
            kill(p2, SIGSTOP);
            kill(p3, SIGCONT);
        }
        sleep(1);

    }

    return 0;

}