// 4) Faça um programa que leia 2 números reais e imprima o resultado das 4
// operações básicas sobre estes 2 números. Verifique o que acontece se o 2º.
// número da entrada for 0 (zero). Capture o sinal de erro de floating point
// (SIGFPE) e repita a experiência anterior.Faça o mesmo agora lendo e
// realizando as operações com inteiros.Explique o que ocorreu.

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void floatHandler(int signal);

int main(void) {
  signal(SIGFPE, floatHandler);

  double d1, d2;
  int n1, n2;

  printf("Escreva o primeiro double: ");
  scanf("%lf", &d1);
  printf("Escreva o segundo double: ");
  scanf("%lf", &d2);

  printf("Soma: %.2f + %.2f = %.2f\n", d1, d2, d1 + d2);
  printf("Subtração: %.2f - %.2f = %.2f\n", d1, d2, d1 - d2);
  printf("Multiplicação: %.2f * %.2f = %.2f\n", d1, d2, d1 * d2);
  printf("Divisão: %.2f / %.2f = %.2f\n", d1, d2, d1 / d2);

  printf("=====================================================\n");

  printf("Escreva o primeiro int: ");
  scanf("%d", &n1);
  printf("Escreva o segundo int: ");
  scanf("%d", &n2);

  printf("Soma: %d + %d = %d\n", n1, n2, n1 + n2);
  printf("Subtração: %d - %d = %d\n", n1, n2, n1 - n2);
  printf("Multiplicação: %d * %d = %d\n", n1, n2, n1 * n2);
  printf("Divisão: %d / %d = %d\n", n1, n2, n1 / n2);
}

void floatHandler(int signal) {
  printf("Sinal de erro de floating point\n");
  exit(1);
}
