#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#define EVER                                                                   \
  ;                                                                            \
  ;

void intHandler(int sinal);
void quitHandler(int sinal);

int main(void) {
  void (*p)(int); // ponteiro para função que recebe int como parâmetro
  p = signal(SIGINT, intHandler); /* SIGINT = Ctrl-C */
  printf("Endereco do manipulador anterior %p\n", p);
  p = signal(SIGQUIT, quitHandler); /* SIGINT = Ctrl-\ */
  printf("Endereco do manipulador anterior %p\n", p);
  puts("Ctrl-C desabilitado. Use Ctrl-\\ para terminar");
  for (EVER)
    ;
}

void intHandler(int sinal) { printf("Você pressionou Ctrl-C (%d)\n", sinal); }

void quitHandler(int sinal) {
  puts("Terminando o processo...\n");
  exit(0);
}
