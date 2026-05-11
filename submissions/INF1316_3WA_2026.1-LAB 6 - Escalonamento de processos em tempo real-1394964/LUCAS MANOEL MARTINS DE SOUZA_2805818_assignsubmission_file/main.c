// LUCAS MANOEL MARTINS DE SOUZA - 2320715 - 3WA 

#define _POSIX_C_SOURCE 199309L  // para nanosleep
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

// PIDs dos três processos filhos
pid_t pid[3];

// estados atuais: 1 = executando, 0 = parado (controlado pelo pai)
int running[3] = {0, 0, 0};

// Func executada por cada filho (p1, p2, p3)
void filho(int id) {
    char letra = 'A' + id;  // 'A' para p1, 'B' para p2, 'C' para p3
    struct timeval tv;
    
    while (1) {
        // obtem o tempo atual para exibir informação
        gettimeofday(&tv, NULL);
        time_t agora = tv.tv_sec;
        struct tm *tm_info = localtime(&agora);
        
        printf("[%02d:%02d:%02d.%03ld] Processo %d (%c) executando...\n",
               tm_info->tm_min, tm_info->tm_sec, 0, tv.tv_usec / 1000,
               id+1, letra);
        fflush(stdout);
        
        // dorme 1 segundo
        sleep(1);
    }
}

// handler para SIGINT (Ctrl+C) - termina todos os filhos e sai
void sigint_handler(int sig) {
    printf("\nEncerrando escalonador...\n");
    for (int i = 0; i < 3; i++) {
        if (pid[i] > 0) {
            kill(pid[i], SIGTERM);
            waitpid(pid[i], NULL, 0);
        }
    }
    exit(0);
}

// eetorna o nuymero de segundos desde o inicio do minuto atual
double segundos_no_minuto(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec % 60) + tv.tv_usec / 1000000.0;
}

// calcula o tempo (em segundos) até o próximo evento (mudança de estado)
// eventos ocorrem nos segundos: 0, 5, 25, 45, 60 (que é 0 do próximo minuto)
double tempo_ate_proximo_evento(double agora) {
    // lista dos instantes de evento dentro de um minuto (ordenados)
    const double eventos[] = {0.0, 5.0, 25.0, 45.0, 60.0};
    int i;
    for (i = 0; i < 5; i++) {
        if (eventos[i] > agora)
            return eventos[i] - agora;
    }
    // se passou do ultimo (60), retorna o tempo ate 0 do proximo minuto
    return 60.0 - agora;
}

int main(void) {
    // configura handler para SIGINT
    signal(SIGINT, sigint_handler);

    // cria os tres processos filhos
    for (int i = 0; i < 3; i++) {
        pid[i] = fork();
        if (pid[i] < 0) {
            perror("fork");
            exit(1);
        }
        if (pid[i] == 0) {
            // codigo do filho
            filho(i);   // i = 0 -> p1, i = 1 -> p2, i = 2 -> p3
            exit(0);    // nunca chega aqui
        }
    }

    // Pai: escalonador
    printf("Escalonador iniciado. PIDs: p1=%d, p2=%d, p3=%d\n", pid[0], pid[1], pid[2]);
    printf("Aguardando início do próximo minuto cheio...\n");

    // Aguarda o início do próximo minuto (para sincronizar com os limites exatos)
    double agora = segundos_no_minuto();
    if (agora > 0.0) {
        double espera = 60.0 - agora;
        struct timespec ts = { (time_t)espera, (long)((espera - (time_t)espera) * 1e9) };
        nanosleep(&ts, NULL);
    }

    // mata os processos e ajusta estado 
    for (int i = 0; i < 3; i++) {
        kill(pid[i], SIGSTOP);
        running[i] = 0;
    }

    printf("Sincronizado com o início do minuto. Iniciando escalonamento periódico.\n");

    // loop principal do escalonador
    while (1) {
        // obtem o tempo atual dentro do minuto
        double t = segundos_no_minuto();

        // determina o estado desejado para cada processo neste instante
        int deseja[3] = {0, 0, 0};

        // p1: entre 5s (inclusive) e 25s (exclusive)
        if (t >= 5.0 && t < 25.0)
            deseja[0] = 1;
        // p2: entre 45s (inclusive) e 60s (exclusive)
        if (t >= 45.0 && t < 60.0)
            deseja[1] = 1;
        // p3: roda quando p1 e p2 não rodam
        if (!deseja[0] && !deseja[1])
            deseja[2] = 1;

        // aplica mudanças de estado (SIGSTOP / SIGCONT)
        for (int i = 0; i < 3; i++) {
            if (deseja[i] && !running[i]) {
                kill(pid[i], SIGCONT);
                running[i] = 1;
                printf("[t=%.3f] Iniciando p%d\n", t, i+1);
            } else if (!deseja[i] && running[i]) {
                kill(pid[i], SIGSTOP);
                running[i] = 0;
                printf("[t=%.3f] Parando p%d\n", t, i+1);
            }
        }

        // calcula quanto tempo ate o proximoo evento (mudança de estado)
        double espera = tempo_ate_proximo_evento(t);

        // dorme ate pouco antes do proximo evento (com margem de 10ms para evitar oversleep)
        if (espera > 0.01) {
            struct timespec ts;
            ts.tv_sec = (time_t)espera;
            ts.tv_nsec = (long)((espera - ts.tv_sec) * 1e9);
            nanosleep(&ts, NULL);
        }
        // se a espera for muito curta, continua no loo
    }

    return 0;
}
