// Faça um programa que tenha um coordenador e dois filhos. 
// Os filhos executam (execvp) um programa que tenha um loop eterno. 
// O pai coordena a execução dos filhos realizando a preempção dos processos, 
// executando um deles por 1 segundo, 
// interrompendo a sua execução e executando o outro por 1 segundo, 
// interrompendo a sua execução e assim sucessivamente. 
// O processo pai fica então coordenando a execução dos filhos, é, na verdade, um escalonador. 
// Faça o processo pai executar por 15 segundos e, ao final, 
// ele mata os processos filhos e termina. Explique como realizou a preempção, 
// se o programa funcionou a contento e as dificuldades encontradas.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;
    printf("Pai iniciado PID: %d\n", getpid());
    pid1 = fork();
    if (pid1 == 0) {
        char *args[] = {"./loop", "1", NULL};
        execvp(args[0], args);
        perror("Erro: Nao conseguiu executar ./loop para o filho 1");
        exit(1);
    }
    pid2 = fork();
    if (pid2 == 0) {
        char *args[] = {"./loop", "2", NULL};
        execvp(args[0], args);
        perror("Erro: Nao conseguiu executar ./loop para o filho 2");
        exit(1);
    }
    kill(pid1, SIGSTOP);
    kill(pid2, SIGSTOP);

    for (int tempo = 0; tempo < 15; tempo++) {
        if (tempo % 2 == 0) {
            printf("\n--- Pai Tempo %ds: Rodando Filho 1 e Pausando Filho 2 ---\n", tempo);
            kill(pid2, SIGSTOP); 
            kill(pid1, SIGCONT); 
        } else {
            printf("\n--- Pai Tempo %ds: Rodando Filho 2 e Pausando Filho 1 ---\n", tempo);
            kill(pid1, SIGSTOP); 
            kill(pid2, SIGCONT); 
        }
        sleep(1); 
    }
    printf("\nTempo maximo atingido\n");
    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    printf("Fim da execucao do programa\n");
    return 0;
}
