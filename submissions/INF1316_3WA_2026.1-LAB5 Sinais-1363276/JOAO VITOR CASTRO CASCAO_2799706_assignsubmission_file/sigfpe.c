/*
 * Lê 2 números, realiza as 4 operações básicas.
 * Testa divisão por zero com float e com inteiro.
 * Captura SIGFPE para inteiros; float por zero = Inf/NaN (sem sinal).
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <setjmp.h>

/* ponto de retorno seguro após SIGFPE */
static jmp_buf ponto_retorno;
static int ocorreu_fpe = 0;

void fpeHandler(int sinal) {
    printf("\n[SIGFPE capturado! sinal=%d] Divisao por zero com inteiro detectada!\n", sinal);
    ocorreu_fpe = 1;
    /* Reinstala handler e retorna ao ponto seguro */
    signal(SIGFPE, fpeHandler);
    longjmp(ponto_retorno, 1); // salta de volta ao setjmp
}

void operacoesFloat(void) {
    float a, b;

    printf("\n======= OPERACOES COM PONTO FLUTUANTE =======\n");
    printf("Digite o 1o. numero real: ");
    scanf("%f", &a);
    printf("Digite o 2o. numero real: ");
    scanf("%f", &b);

    printf("\n%.2f + %.2f = %.2f\n", a, b, a + b);
    printf("%.2f - %.2f = %.2f\n", a, b, a - b);
    printf("%.2f * %.2f = %.2f\n", a, b, a * b);

     //resulta em +Inf, -Inf ou NaN conforme IEEE 754 */
    float resultado = a / b;
    if (b == 0.0f) {
        printf("%.2f / %.2f = %f  <- NOTA: float/0 = Inf ou NaN (IEEE 754, sem SIGFPE!)\n",
               a, b, resultado);
    } else {
        printf("%.2f / %.2f = %.6f\n", a, b, resultado);
    }
}

void operacoesInteiro(void) {
    int a, b;

    printf("\n======= OPERACOES COM INTEIROS =======\n");
    printf("Digite o 1o. numero inteiro: ");
    scanf("%d", &a);
    printf("Digite o 2o. numero inteiro: ");
    scanf("%d", &b);

    printf("\n%d + %d = %d\n", a, b, a + b);
    printf("%d - %d = %d\n", a, b, a - b);
    printf("%d * %d = %d\n", a, b, a * b);

    /* Divisão inteira por zero SIM gera SIGFPE (exceção de hardware DIV) */
    if (setjmp(ponto_retorno) == 0) {
        /* tenta a divisão */
        int resultado = a / b;
        if (b == 0) {
            printf("%d / %d = erro\n", a, b);
        } else {
            printf("%d / %d = %d\n", a, b, resultado);
        }
    } else {
        /* Chegamos aqui via longjmp do handler SIGFPE */
        printf("Divisao inteira por zero interceptada com sucesso pelo SIGFPE handler!\n");
    }
}

int main(void) {
    /* Instala o handler de SIGFPE */
    signal(SIGFPE, fpeHandler);
    printf("Handler SIGFPE instalado.\n");

    /* Teste com ponto flutuante */
    operacoesFloat();

    /* Teste com inteiros */
    operacoesInteiro();

    printf("\nPrograma concluido normalmente.\n");
    return 0;
}