/*
 * Exercício 3 - filhocidio.c
 * Pai cria filho e o mata após 2 segundos.
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

#define EVER ;;


// Descomentar cada define dependendo doq for testar

#define OPCAO 'a'   /* loop eterno      */
/* #define OPCAO 'b' */  /* sleep(3)          */
/* #define OPCAO 'c' */  /* execvp sleep5     */
/* #define OPCAO 'd' */  /* execvp sleep15    */

void filho(void);

int main(void) {
    pid_t pid;
    int status;

    printf("PAI (PID %d): criando filho...\n", getpid());

    pid = fork();

    if (pid < 0) {
        perror("Erro no fork");
        exit(1);
    }

    if (pid == 0) {
        /* PROCESSO FILHO */
        filho();
        exit(0); /* só alcançado na opção b se sleep terminar antes */
    }

    /* ---- PROCESSO PAI ---- */
    printf("PAI: filho criado com PID %d\n", pid);
    printf("PAI: aguardando 2 segundos antes de matar o filho...\n");
    sleep(2);

    printf("PAI: enviando SIGKILL para filho PID %d\n", pid);
    kill(pid, SIGKILL);

    /* Aguarda o filho */
    waitpid(pid, &status, 0);

    if (WIFSIGNALED(status)) {
        printf("PAI: filho terminou por sinal %d\n", WTERMSIG(status));
    } else if (WIFEXITED(status)) {
        printf("PAI: filho terminou normalmente com codigo %d\n", WEXITSTATUS(status));
    }

    printf("PAI: terminando.\n");
    return 0;
}

void filho(void) {
    printf("FILHO (PID %d): iniciando com opcao '%c'\n", getpid(), OPCAO);

#if OPCAO == 'a'
    /* loop eterno */
    printf("FILHO: entrando em loop eterno (for EVER)...\n");
    for(EVER) {
    }

#elif OPCAO == 'b'
    /* sleep(3) */
    printf("FILHO: dormindo \n");
    sleep(3);
    /* o filho é morto antes de acordar */
    printf("FILHO: acordado \n");

#elif OPCAO == 'c'
    /* OPÇÃO C: execvp sleep5 (dorme 5 segundos) */
    printf("FILHO: executando sleep5 via execvp\n");
    char *args[] = {"./sleep5", NULL};
    execvp("./sleep5", args);
    perror("execvp sleep5 falhou");
    exit(1);

#elif OPCAO == 'd'
    /* execvp sleep15 (dorme 15 segundos) */
    printf("FILHO: executando sleep15 via execvp\n");
    char *args[] = {"./sleep15", NULL};
    execvp("./sleep15", args);
    perror("execvp sleep15 falhou");
    exit(1);
#endif
}

