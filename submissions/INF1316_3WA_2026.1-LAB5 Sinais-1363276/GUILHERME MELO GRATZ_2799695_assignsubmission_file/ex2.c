/*2) Tente fazer um programa para interceptar o sinal SIGKILL. Você conseguiu?
 * Explique. */
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

#define EVER                                                                   \
  ;                                                                            \
  ;

void trataKill(int sinal);

int main(void) {
  printf("Exercicio 2 iniciado...\n");

  signal(SIGKILL, trataKill);
  for (EVER)
    ;
  return 0;
}

void trataKill(int sinal) { printf("Kill recebido, programa nao terminado\n"); }
