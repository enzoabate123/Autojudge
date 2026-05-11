#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>

#define NPROC 3

static pid_t filhos[NPROC] = {-1, -1, -1};
static volatile sig_atomic_t encerrar = 0;

/* Aqui tratamos o Ctrl+C */
static void trata_sigint(int sinal) {
    (void)sinal;
    encerrar = 1;
}

/* Aqui obtemos o tempo atual */
static void tempo_atual(struct timeval *t) {
    if (gettimeofday(t, NULL) == -1) {
        perror("gettimeofday");
        exit(EXIT_FAILURE);
    }
}

/* Aqui obtemos o segundo atual do minuto */
static int segundo_do_minuto(void) {
    struct timeval t;
    tempo_atual(&t);
    return (int)(t.tv_sec % 60);
}

/* Aqui retornamos o nome do processo */
static const char *nome_processo(int id) {
    switch (id) {
        case 0: return "P1";
        case 1: return "P2";
        default: return "P3";
    }
}

/* Aqui decidimos qual processo deve executar */
static int processo_do_instante(int s) {
    if (s >= 5 && s < 25) {
        return 0;
    }

    if (s >= 45 && s < 60) {
        return 1;
    }

    return 2;
}

/* Aqui verificamos se o filho pode imprimir nesse instante */
static int instante_valido_para_filho(int id, int s) {
    return processo_do_instante(s) == id;
}

/* Aqui fazemos uma pequena espera */
static void dorme_ms(long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

/* Aqui executamos o loop de cada filho */
static void trabalho_filho(int id) {
    const char *nome = nome_processo(id);
    int ultimo_segundo_impresso = -1;

    raise(SIGSTOP);

    while (1) {
        struct timeval t;
        int s;

        tempo_atual(&t);
        s = (int)(t.tv_sec % 60);

        if (instante_valido_para_filho(id, s) && s != ultimo_segundo_impresso) {
            printf("[%s | pid=%d] executando | epoch=%ld | segundo_do_minuto=%d\n",
                   nome, (int)getpid(), (long)t.tv_sec, s);
            fflush(stdout);
            ultimo_segundo_impresso = s;
        }

        dorme_ms(10);
    }
}

/* Aqui criamos os três filhos */
static void cria_filhos(void) {
    for (int i = 0; i < NPROC; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            trabalho_filho(i);
            _exit(EXIT_SUCCESS);
        }

        filhos[i] = pid;
    }
}

/* Aqui paramos todos os filhos */
static void para_todos(void) {
    for (int i = 0; i < NPROC; i++) {
        if (filhos[i] > 0) {
            kill(filhos[i], SIGSTOP);
        }
    }
}

/* Aqui deixamos apenas um filho executando */
static void executa_somente(int idx) {
    para_todos();

    if (filhos[idx] > 0) {
        if (kill(filhos[idx], SIGCONT) == -1 && errno != ESRCH) {
            perror("kill(SIGCONT)");
            exit(EXIT_FAILURE);
        }
    }
}

/* Aqui encerramos os filhos */
static void encerra_filhos(void) {
    for (int i = 0; i < NPROC; i++) {
        if (filhos[i] > 0) {
            kill(filhos[i], SIGTERM);
        }
    }

    for (int i = 0; i < NPROC; i++) {
        if (filhos[i] > 0) {
            waitpid(filhos[i], NULL, 0);
        }
    }
}

int main(void) {
    if (signal(SIGINT, trata_sigint) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    cria_filhos();
    para_todos();

    int atual = -1;

    while (!encerrar) {
        int s = segundo_do_minuto();
        int prox = processo_do_instante(s);

        if (prox != atual) {
            executa_somente(prox);
            atual = prox;

            printf("[ESCALONADOR] segundo=%d -> %s ativo\n",
                   s, nome_processo(prox));
            fflush(stdout);
        }

        dorme_ms(10);
    }

    para_todos();
    encerra_filhos();

    return EXIT_SUCCESS;
}