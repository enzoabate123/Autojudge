#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static void criar_filho_suspenso(pid_t *pid, const char *nome) {
    *pid = fork();
    if (*pid < 0) {
        perror("fork");
        exit(1);
    }

    if (*pid == 0) {
        char *args[] = {"./loop", (char *)nome, NULL};
        raise(SIGSTOP);
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    }
}

int main(void) {
    pid_t pid1, pid2;
    int ativo = 1;

    setvbuf(stdout, NULL, _IONBF, 0);

    printf("=== Escalonador iniciado (PID %d) ===\n", getpid());
    criar_filho_suspenso(&pid1, "FILHO_1");
    criar_filho_suspenso(&pid2, "FILHO_2");

    waitpid(pid1, NULL, WUNTRACED);
    waitpid(pid2, NULL, WUNTRACED);

    printf("Pai: ambos os filhos foram criados suspensos.\n");
    printf("Pai: liberando o FILHO_1 para executar primeiro.\n\n");
    kill(pid1, SIGCONT);

    for (int segundo = 1; segundo <= 15; segundo++) {
        sleep(1);
        printf("\n--- [%d s] Preempcao ---\n", segundo);

        if (ativo == 1) {
            kill(pid1, SIGSTOP);
            kill(pid2, SIGCONT);
            puts("Pai: FILHO_1 pausado; FILHO_2 retomado.");
            ativo = 2;
        } else {
            kill(pid2, SIGSTOP);
            kill(pid1, SIGCONT);
            puts("Pai: FILHO_2 pausado; FILHO_1 retomado.");
            ativo = 1;
        }
    }

    puts("\nPai: tempo total de 15 segundos atingido. Encerrando os filhos...");
    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    puts("Pai: escalonador finalizado com sucesso.");

    return 0;
}
