// 3) Execute e explique o funcionamento de filhocidio.c, com as 4 opções:
// d- execvp(sleep15) /* filho executa o programa sleep15 */
// Explique o que ocorreu em cada programa.

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define EVER                                                                   \
  ;                                                                            \
  ;

void childhandler(int signo);

int delay;

int main(int argc, char *argv[]) {
  pid_t pid;
  signal(SIGCHLD, childhandler);
  if ((pid = fork()) < 0) {
    fprintf(stderr, "Erro ao criar filho\n");
    exit(-1);
  }
  if (pid == 0) /* child */
  {
    char *args[] = {"sleep", "15", NULL}; // argv para o execvp
    execvp("sleep", args);
    // se chegou aqui, execvp falhou
    perror("execvp falhou");
    exit(-1);
    /* ou sleep(3); ou, no próximo exercício, execvp(argv[2], argv);*/
  } else /* parent */
  {
    sscanf(argv[1], "%d", &delay); /* read delay from command line */
    sleep(delay);
    printf("Program %s exceeded limit of %d seconds!\n", argv[2], delay);
    kill(pid, SIGKILL);
  }
  return 0;
}

void childhandler(int signo) /* Executed if child dies before parent */
{
  int status;
  pid_t pid = wait(&status);
  printf("Child %d terminated within %d seconds com estado %d.\n", pid, delay,
         status);
  exit(0);
}
