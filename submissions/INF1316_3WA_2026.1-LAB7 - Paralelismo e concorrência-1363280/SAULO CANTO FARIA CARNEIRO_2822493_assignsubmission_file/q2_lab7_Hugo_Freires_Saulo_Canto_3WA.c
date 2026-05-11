//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab7_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <pthread.h> //biblioteca das threads

#define TAM_VETOR 10000 
#define NUM_IRMAOS 10 

int n[TAM_VETOR];
double tempos_threads[NUM_IRMAOS];

void *trabalhador(void *arg) {
    int id = *((int *)arg); //converte o parametro para int (pegando o lugar apontado pelo cast do argumento)

    struct timeval start, end;
    gettimeofday(&start, NULL); //pega tempo inicial

    for (int j = 0; j < TAM_VETOR; j++) {
        n[j] = (n[j] * 2) + 2;
        //printf("Thread %d: n[%d] = %d \n", id, j, n[j]);
    }

    gettimeofday(&end, NULL);   //pega tempo final
    tempos_threads[id-1] = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0; // armazena no vetor a duracao da thread

    pthread_exit(NULL); //finaliza thread
}

int main(void) {
    pthread_t threads[NUM_IRMAOS]; //vetor de threads
    int ids[NUM_IRMAOS]; //vetor de ids
    struct timeval t_start, t_end; //estrutura do tempo

    for(int i = 0; i < TAM_VETOR; i++){
        n[i] = 5;
    }

    gettimeofday(&t_start, NULL); //comeca timer

    for (int i = 0; i < NUM_IRMAOS; i++) {
        ids[i] = i + 1; //id da thread 
        pthread_create(&threads[i], NULL, trabalhador, &ids[i]); //defome o endereco da thread e a funcaoq ue ela vai executar
    }

    for (int i = 0; i < NUM_IRMAOS; i++){
        pthread_join(threads[i], NULL); //espera threads acabar
    }

    gettimeofday(&t_end, NULL); //acaba timer

    printf("\n================ RELATÓRIO FINAL (THREADS) ================\n");
    for(int i = 0; i < NUM_IRMAOS; i++) {
        printf("Thread %d - Tempo: %.6f s\n", i + 1, tempos_threads[i]);
    }

    int sucesso = 1;
    for (int i = 1; i < TAM_VETOR; i++) if (n[i] != n[0]) { sucesso = 0; break; }

    if (sucesso){
        printf("Sucesso! Todos valores sao iguais\n");
    }
    else{
        printf("Resultado: Foram encontrados valores diferentes!\n");
        printf("Exemplo: n[0]=%d, n[1]=%d\n", n[0], n[1]);
    }

    printf("Tempo Total de Execução: %.6f s\n", (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_usec - t_start.tv_usec) / 1000000.0);
    printf("===========================================================\n");

    return 0;
}