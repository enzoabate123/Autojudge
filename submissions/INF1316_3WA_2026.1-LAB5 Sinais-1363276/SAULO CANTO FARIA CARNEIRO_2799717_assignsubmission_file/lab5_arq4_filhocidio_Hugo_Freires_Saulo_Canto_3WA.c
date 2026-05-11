#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t filho_terminou = 0;
static volatile sig_atomic_t ultimo_status = 0;
static pid_t pid_filho = -1;

static void childhandler(int sinal) {
    int status;
    pid_t pid;
    (void)sinal;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (pid == pid_filho) {
            filho_terminou = 1;
            ultimo_status = status;
        }
    }
}

static void executar_modo(const char *modo) {
    if (strcmp(modo, "loop") == 0) {
        for (;;) {
        }
    } else if (strcmp(modo, "sleep3") == 0) {
        puts("Filho: executando sleep(3)...");
        fflush(stdout);
        sleep(3);
        puts("Filho: terminou o sleep(3).");
        exit(0);
    } else if (strcmp(modo, "sleep5") == 0) {
        execl("./sleep5", "./sleep5", (char *)NULL);
        perror("Erro ao executar ./sleep5");
        exit(1);
    } else if (strcmp(modo, "sleep15") == 0) {
        execl("./sleep15", "./sleep15", (char *)NULL);
        perror("Erro ao executar ./sleep15");
        exit(1);
    } else {
        fprintf(stderr, "Modo invalido: %s\n", modo);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    int delay;
    int status = 0;
    unsigned int restante;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <limite_em_segundos> <loop|sleep3|sleep5|sleep15>\n", argv[0]);
        return 1;
    }

    delay = atoi(argv[1]);
    if (delay <= 0) {
        fprintf(stderr, "O limite deve ser um inteiro positivo.\n");
        return 1;
    }

    signal(SIGCHLD, childhandler);

    pid_filho = fork();
    if (pid_filho < 0) {
        perror("fork");
        return 1;
    }

    if (pid_filho == 0) {
        executar_modo(argv[2]);
    }

    printf("Pai: criou o filho %d e aguardara ate %d segundos.\n", pid_filho, delay);
    fflush(stdout);

    restante = sleep((unsigned int)delay);
    if (filho_terminou) {
        if (WIFEXITED(ultimo_status)) {
            printf("Pai: o filho %d terminou antes do limite com codigo %d.\n",
                   pid_filho, WEXITSTATUS(ultimo_status));
        } else if (WIFSIGNALED(ultimo_status)) {
            printf("Pai: o filho %d terminou antes do limite por sinal %d.\n",
                   pid_filho, WTERMSIG(ultimo_status));
        }
        printf("Pai: o sleep foi interrompido com %u segundo(s) restantes.\n", restante);
        return 0;
    }

    printf("Pai: o filho %d excedeu o limite de %d segundos. Enviando SIGKILL...\n",
           pid_filho, delay);
    fflush(stdout);

    if (kill(pid_filho, SIGKILL) < 0 && errno != ESRCH) {
        perror("kill");
        return 1;
    }

    if (waitpid(pid_filho, &status, 0) < 0) {
        if (filho_terminou) {
            status = ultimo_status;
        } else {
            perror("waitpid");
            return 1;
        }
    }

    if (WIFSIGNALED(status)) {
        printf("Pai: o filho %d foi encerrado pelo sinal %d.\n", pid_filho, WTERMSIG(status));
    }

    return 0;
}
