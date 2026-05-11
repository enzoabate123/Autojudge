#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define NUM_WORKERS 10

int *criar_vetor_compartilhado(int tamanho) {
    int *ptr = mmap(NULL, tamanho * sizeof(int),
                    PROT_READ | PROT_WRITE,
                    MAP_SHARED | MAP_ANONYMOUS,
                    -1, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    return ptr;
}


void inicializar_vetor(int *vec, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        vec[i] = 1;
    }
}


void trabalhador(int *vec, int tamanho, int id) {
    for (int i = 0; i < tamanho; i++) {
        vec[i] = vec[i] * 2 + 2;
    }
    (void)id;
}

int verificar_vetor(int *vec, int tamanho) {
    int min_val = vec[0], max_val = vec[0];
    int primeiro = vec[0];
    int todos_iguais = 1;
    int count_distintos = 0;

   
    int vals[64];
    int cnts[64];
    int n_vals = 0;

    for (int i = 0; i < tamanho; i++) {
        if (vec[i] < min_val) min_val = vec[i];
        if (vec[i] > max_val) max_val = vec[i];
        if (vec[i] != primeiro) todos_iguais = 0;

        int encontrado = 0;
        for (int j = 0; j < n_vals; j++) {
            if (vals[j] == vec[i]) { cnts[j]++; encontrado = 1; break; }
        }
        if (!encontrado && n_vals < 64) {
            vals[n_vals] = vec[i];
            cnts[n_vals] = 1;
            n_vals++;
        }
    }
    count_distintos = n_vals;

    printf("  Valor minimo encontrado : %d\n", min_val);
    printf("  Valor maximo encontrado : %d\n", max_val);
    printf("  Valores distintos       : %d\n", count_distintos);

    int mostrar = count_distintos < 10 ? count_distintos : 10;
    printf("  Primeiros valores distintos (valor : ocorrencias):\n");
    for (int j = 0; j < mostrar; j++) {
        printf("    %d : %d vezes\n", vals[j], cnts[j]);
    }

    if (todos_iguais) {
        printf("  RESULTADO: TODAS as posicoes valem %d\n", primeiro);
    } else {
        printf("  RESULTADO: As posicoes NAO sao todas iguais (race condition!)\n");
    }
    return todos_iguais;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <tamanho_do_vetor>\n", argv[0]);
        fprintf(stderr, "  Ex: %s 10000\n", argv[0]);
        return 1;
    }

    int tamanho = atoi(argv[1]);
    if (tamanho <= 0) {
        fprintf(stderr, "Tamanho invalido.\n");
        return 1;
    }

    printf("\nLAB4 Ex2\n");
    printf("Tamanho do vetor  : %d posicoes\n", tamanho);
    printf("Num. trabalhadores: %d processos irmaos\n", NUM_WORKERS);
    printf("vec[i] = vec[i] * 2 + 2\n");

    int *vec = criar_vetor_compartilhado(tamanho);
    inicializar_vetor(vec, tamanho);

    fflush(stdout); 


    pid_t pids[NUM_WORKERS];
    for (int w = 0; w < NUM_WORKERS; w++) {
        pids[w] = fork();
        if (pids[w] < 0) {
            perror("fork");
            exit(1);
        }
        if (pids[w] == 0) {
            /* Filho: executa trabalho e termina */
            trabalhador(vec, tamanho, w);
            exit(0);
        }
    }

    /* Pai espera todos os filhos terminarem */
    for (int w = 0; w < NUM_WORKERS; w++) {
        waitpid(pids[w], NULL, 0);
    }

    printf("Verificacao do vetor resultante:\n");
    verificar_vetor(vec, tamanho);

    munmap(vec, tamanho * sizeof(int));
    return 0;
}
