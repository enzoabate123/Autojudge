#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void sigfpe_handler(int sig)
{
    (void)sig;
    const char msg[] =
        "SIGFPE capturado: erro aritmetico (divisao por zero). Encerrando.\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    _exit(1);
}

static int parse_mode(const char *mode, int *is_int, int *use_sigfpe)
{
    if (strcmp(mode, "real") == 0) {
        *is_int = 0;
        *use_sigfpe = 0;
        return 1;
    }
    if (strcmp(mode, "real_sigfpe") == 0) {
        *is_int = 0;
        *use_sigfpe = 1;
        return 1;
    }
    if (strcmp(mode, "int") == 0) {
        *is_int = 1;
        *use_sigfpe = 0;
        return 1;
    }
    if (strcmp(mode, "int_sigfpe") == 0) {
        *is_int = 1;
        *use_sigfpe = 1;
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    int is_int = 0;
    int use_sigfpe = 0;

    if (argc != 2 || !parse_mode(argv[1], &is_int, &use_sigfpe)) {
        fprintf(stderr,
                "Uso: %s <modo>\n"
                "Modos:\n"
                "  real         -> reais sem handler SIGFPE\n"
                "  real_sigfpe  -> reais com handler SIGFPE\n"
                "  int          -> inteiros sem handler SIGFPE\n"
                "  int_sigfpe   -> inteiros com handler SIGFPE\n",
                argv[0]);
        return 1;
    }

    if (use_sigfpe) {
        signal(SIGFPE, sigfpe_handler);
    }

    if (!is_int) {
        double a = 0.0;
        double b = 0.0;

        printf("Digite 2 numeros reais: ");
        fflush(stdout);

        if (scanf("%lf %lf", &a, &b) != 2) {
            fprintf(stderr, "Entrada invalida para reais.\n");
            return 2;
        }

        printf("Soma: %.6f\n", a + b);
        printf("Subtracao: %.6f\n", a - b);
        printf("Multiplicacao: %.6f\n", a * b);
        printf("Divisao: %.6f\n", a / b);
        return 0;
    }

    {
        long long a = 0;
        long long b = 0;

        printf("Digite 2 numeros inteiros: ");
        fflush(stdout);

        if (scanf("%lld %lld", &a, &b) != 2) {
            fprintf(stderr, "Entrada invalida para inteiros.\n");
            return 2;
        }

        printf("Soma: %lld\n", a + b);
        printf("Subtracao: %lld\n", a - b);
        printf("Multiplicacao: %lld\n", a * b);
        printf("Divisao: %lld\n", a / b);
    }

    return 0;
}
