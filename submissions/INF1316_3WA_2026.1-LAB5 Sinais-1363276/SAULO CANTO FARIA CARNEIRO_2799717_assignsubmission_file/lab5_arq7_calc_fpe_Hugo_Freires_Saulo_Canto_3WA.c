#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void tratador_fpe(int sinal) {
    printf("\n[TRATADOR] Sinal SIGFPE (%d) capturado.\n", sinal);
    printf("[TRATADOR] Ocorreu uma divisao inteira por zero; o processo sera encerrado.\n");
    fflush(stdout);
    exit(1);
}

static void imprimir_real(float a, float b) {
    float divisao = a / b;

    puts("\nOperacoes com numeros reais:");
    printf("Soma: %.2f\n", a + b);
    printf("Subtracao: %.2f\n", a - b);
    printf("Multiplicacao: %.2f\n", a * b);

    if (isinf(divisao)) {
        printf("Divisao: %f (infinito IEEE 754)\n", divisao);
    } else if (isnan(divisao)) {
        printf("Divisao: nan\n");
    } else {
        printf("Divisao: %.2f\n", divisao);
    }
}

static void imprimir_int(int a, int b) {
    puts("\nOperacoes com numeros inteiros:");
    printf("Soma: %d\n", a + b);
    printf("Subtracao: %d\n", a - b);
    printf("Multiplicacao: %d\n", a * b);
    printf("Divisao: %d\n", a / b);
}

int main(int argc, char *argv[]) {
    float fr1, fr2;
    setvbuf(stdout, NULL, _IONBF, 0);
    int i1, i2;
    int usar_tratador = (argc > 1 && strcmp(argv[1], "--capturar") == 0);

    if (usar_tratador) {
        signal(SIGFPE, tratador_fpe);
    }

    printf("Modo atual: %s\n", usar_tratador ? "com tratador de SIGFPE" : "sem tratador de SIGFPE");
    printf("Digite dois numeros reais: ");
    fflush(stdout);
    if (scanf("%f %f", &fr1, &fr2) != 2) {
        fprintf(stderr, "Entrada invalida para reais.\n");
        return 1;
    }

    imprimir_real(fr1, fr2);

    printf("\nDigite dois numeros inteiros: ");
    fflush(stdout);
    if (scanf("%d %d", &i1, &i2) != 2) {
        fprintf(stderr, "Entrada invalida para inteiros.\n");
        return 1;
    }

    imprimir_int(i1, i2);
    return 0;
}
