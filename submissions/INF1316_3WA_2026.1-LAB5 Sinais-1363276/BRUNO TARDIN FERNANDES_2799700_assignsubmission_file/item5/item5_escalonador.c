#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static pid_t cria_filho(const char *nome)
{
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        /* Garante que o pai comece o controle com o filho parado. */
        raise(SIGSTOP);
        char *args[] = {"./loop_eterno", (char *)nome, NULL};
        execvp(args[0], args);
        perror("execvp loop_eterno");
        _exit(1);
    }

    return pid;
}

static void mata_e_espera(pid_t pid)
{
    if (pid <= 0) {
        return;
    }

    if (kill(pid, SIGKILL) < 0 && errno != ESRCH) {
        fprintf(stderr, "Erro ao matar %d: %s\n", pid, strerror(errno));
    }

    if (waitpid(pid, NULL, 0) < 0 && errno != ECHILD) {
        fprintf(stderr, "Erro no waitpid(%d): %s\n", pid, strerror(errno));
    }
}

static int espera_filho_parar(pid_t pid)
{
    int status = 0;
    if (waitpid(pid, &status, WUNTRACED) < 0) {
        fprintf(stderr, "Erro aguardando filho %d parar: %s\n", pid, strerror(errno));
        return -1;
    }
    if (!WIFSTOPPED(status)) {
        fprintf(stderr, "Filho %d nao parou como esperado.\n", pid);
        return -1;
    }
    return 0;
}

int main(void)
{
    const int quantum_s = 1;
    const int duracao_total_s = 15;

    pid_t filho1 = cria_filho("FILHO1");
    if (filho1 < 0) {
        return 1;
    }

    pid_t filho2 = cria_filho("FILHO2");
    if (filho2 < 0) {
        mata_e_espera(filho1);
        return 1;
    }

    if (espera_filho_parar(filho1) < 0 || espera_filho_parar(filho2) < 0) {
        mata_e_espera(filho1);
        mata_e_espera(filho2);
        return 1;
    }

    printf("Pai coordenador iniciado. filho1=%d, filho2=%d\n", filho1, filho2);
    fflush(stdout);

    for (int t = 0; t < duracao_total_s; t++) {
        pid_t atual = (t % 2 == 0) ? filho1 : filho2;
        const char *nome = (t % 2 == 0) ? "FILHO1" : "FILHO2";

        printf("[t=%2d] Executando %s por %d segundo\n", t, nome, quantum_s);
        fflush(stdout);

        if (kill(atual, SIGCONT) < 0 && errno != ESRCH) {
            fprintf(stderr, "Erro SIGCONT em %d: %s\n", atual, strerror(errno));
        }

        sleep(quantum_s);

        if (kill(atual, SIGSTOP) < 0 && errno != ESRCH) {
            fprintf(stderr, "Erro SIGSTOP em %d: %s\n", atual, strerror(errno));
        }
    }

    printf("Tempo total (%d s) encerrado. Matando filhos...\n", duracao_total_s);
    fflush(stdout);

    mata_e_espera(filho1);
    mata_e_espera(filho2);

    puts("Pai coordenador terminou.");
    return 0;
}
