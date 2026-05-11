#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <pthread.h>

#define TAM 10000
#define QTD_FILHOS 10

int array_proc[TAM];
int array_thread[TAM];

long calculate_time_diff(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
}

void verify_array(int *arr, const char* context) {
    int first_val = arr[0];
    int all_equal = 1;
    for (int i = 1; i < TAM; i++) {
        if (arr[i] != first_val) {
            all_equal = 0;
            break;
        }
    }
    
    if (all_equal) {
        printf("[%s] Todas as posições são iguais (Valor: %d).\n", context, first_val);
    } 
    else {
        printf("[%s] ERRO! As posições possuem valores diferentes (Ex: arr[0]=%d, arr[TAM-1]=%d).\n", context, arr[0], arr[TAM-1]);
    }
}

void init_array(int *arr) {
    for (int i = 0; i < TAM; i++) {
        arr[i] = 5;
    }
}

void* thread_worker(void* arg) {
    int id = *((int*)arg);
    struct timeval start, end;
    gettimeofday(&start, NULL);
    for (int i = 0; i < TAM; i++) {
        array_thread[i] = array_thread[i] * 2 + 2;
    }
    gettimeofday(&end, NULL);  
    long diff = calculate_time_diff(start, end);
    printf("Thread %d executou em: %ld us\n", id, diff); 
    pthread_exit(NULL);
}

void run_threads() {
    printf("\n--- INICIANDO TESTE COM THREADS ---\n");
    init_array(array_thread);
    pthread_t threads[QTD_FILHOS];
    int thread_ids[QTD_FILHOS];

    for (int i = 0; i < QTD_FILHOS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_worker, &thread_ids[i]);
    }

    for (int i = 0; i < QTD_FILHOS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    verify_array(array_thread, "Threads");
}

void run_processes() {
    printf("\n--- INICIANDO TESTE COM PROCESSOS ---\n");
    init_array(array_proc);

    for (int i = 0; i < QTD_FILHOS; i++) {
        pid_t pid = fork();
        
        if (pid == 0) {
            struct timeval start, end;
            gettimeofday(&start, NULL);      
            for (int j = 0; j < TAM; j++) {
                array_proc[j] = array_proc[j] * 2 + 2;
            }

            gettimeofday(&end, NULL);
            long diff = calculate_time_diff(start, end);
            printf("Processo filho %d executou em: %ld us\n", i, diff);
            
            exit(0);
        }
    }
    for (int i = 0; i < QTD_FILHOS; i++) {
        wait(NULL);
    }
    
    verify_array(array_proc, "Processos");
}

int main() {
    run_processes();
    run_threads();
    printf("\nTestes concluídos.\n");
    return 0;
}