#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int n = 1;
    pid_t filho1, filho2, filho3;

    filho1 = fork(); // cria o primeiro processo filho

    if (filho1 < 0) {
        printf("Erro ao criar filho1.\n");
        exit(1);
    }

    if (filho1 == 0) { // código executado apenas pelo filho1
        for (int i = 0; i < 1000; i++) {
            n += 1; // filho1 soma 1 a cada iteração
            printf("processo filho1, pid=%d, n=%d\n", getpid(), n);
        }
        exit(0); // garante que o filho1 não continue executando o restante do código
    }

    filho2 = fork(); // apenas o pai chega aqui e cria o segundo filho

    if (filho2 < 0) {
        printf("Erro ao criar filho2.\n");
        exit(1);
    }

    if (filho2 == 0) { // código executado apenas pelo filho2
        for (int i = 0; i < 1000; i++) {
            n += 10; // filho2 soma 10 a cada iteração
            printf("processo filho2, pid=%d, n=%d\n", getpid(), n);
        }
        exit(0); // impede que o filho2 crie o filho3
    }

    filho3 = fork(); // novamente, só o pai executa e cria o terceiro filho

    if (filho3 < 0) {
        printf("Erro ao criar filho3.\n");
        exit(1);
    }

    if (filho3 == 0) { // código executado apenas pelo filho3
        for (int i = 0; i < 1000; i++) {
            n += 100; // filho3 soma 100 a cada iteração
            printf("processo filho3, pid=%d, n=%d\n", getpid(), n);
        }
        exit(0); // encerra o filho3
    }

    // o pai espera todos os filhos terminarem
    waitpid(filho1, NULL, 0);
    waitpid(filho2, NULL, 0);
    waitpid(filho3, NULL, 0);

    printf("processo pai terminou apos todos os filhos.\n");

    return 0;
}