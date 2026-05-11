#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void erroMatematico(int sinal) {
    printf("\nERRO!! Sinal %d (SIGFPE): Divisao por zero detectada pelo hardware!\n", sinal);
    exit(1);
}

int main() {
    signal(SIGFPE, erroMatematico); // configura o handler 

    float f1, f2;
    printf("(float) Digite dois numeros reais: ");
    scanf("%f %f", &f1, &f2);
    printf("Soma: %f\nSub: %f\nMult: %f\n", f1+f2, f1-f2, f1*f2);
    printf("Divisao FLOAT: %f\n", f1/f2); 

    int i1, i2;
    printf("\n(int) Digite dois numeros inteiros: ");
    scanf("%d %d", &i1, &i2);
    printf("Soma: %d\nSub: %d\nMult: %d\n", i1+i2, i1-i2, i1*i2);
    printf("Divisao INTEIRA: %d\n", i1/i2); // Aqui a CPU joga a exceção

    return 0;
}