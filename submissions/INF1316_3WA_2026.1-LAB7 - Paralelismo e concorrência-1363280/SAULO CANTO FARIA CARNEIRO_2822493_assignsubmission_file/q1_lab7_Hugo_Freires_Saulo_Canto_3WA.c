//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab7_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/time.h> 
#include <math.h>

#define TAM_VETOR 10000 
#define NUM_IRMAOS 10 
#define VALOR_ESPERADO 7166

int main(void){
    int segmento;
    struct timeval t_start, t_end;
    
    segmento = shmget(IPC_PRIVATE, (sizeof(int)*TAM_VETOR) + (sizeof(double)*NUM_IRMAOS), IPC_CREAT | 0666);    //aloca um espaco de memoria

    int *n = (int *) shmat(segmento, 0, 0); //cria um ponteiro e torna o espaco de memoria compartilhado
    double *tempos_compartilhados = (double *)(n + TAM_VETOR); //compartilha tambem o vetor de tempos

    for(int i = 0; i < TAM_VETOR; i++){
        n[i] = 5;
    }

    gettimeofday(&t_start, NULL); //comeca timer

    for (int i = 0; i < NUM_IRMAOS; i++){
        if (fork() == 0){
            struct timeval start, end;
            gettimeofday(&start, NULL);     //comeca timer processo

            for(int j = 0; j < TAM_VETOR; j++){
                n[j] = (n[j] * 2) + 2;
                //printf("[Filho %d] Posicao %d: %d\n", i + 1, j,n[j]);
            }

            gettimeofday(&end, NULL); //termina timer processo
            
            double segundos = (double)(end.tv_sec - start.tv_sec);
            double microsegundos = (double)(end.tv_usec - start.tv_usec);

            tempos_compartilhados[i] = segundos + (microsegundos / 1000000.0); // armazena tempo do processo

            exit(0);
        }
    }

    for(int i = 0; i < NUM_IRMAOS; i++){
        wait(NULL); // espera fim todos processos
    } 

    gettimeofday(&t_end, NULL); // fim timer total

    printf("\n================ RELATÓRIO FINAL (MEMÓRIA COMPARTILHADA) ================\n");

    for(int i = 0; i < NUM_IRMAOS; i++) {
        printf("Irmao %d - Tempo de processamento: %.6f s\n", i + 1, tempos_compartilhados[i]);
    }

    int sucesso = 1;
    int indice_erro = -1;

    for (int i = 0; i < TAM_VETOR; i++){ // verifica valor errado
        if (n[i] != VALOR_ESPERADO){ 
            sucesso = 0;
            indice_erro = i;
            break; 
        }
    }    

    if (sucesso == 1) {
        printf("Status do Vetor: SUCESSO - Todos os valores sao %d\n", VALOR_ESPERADO);
    } else {
        printf("Status do Vetor: ERRO!\n");
        printf("Exemplo de falha no indice [%d]: Esperado %d, Encontrado %d\n", indice_erro, VALOR_ESPERADO, n[indice_erro]);
    }

    double tempo_total = (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_usec - t_start.tv_usec) / 1000000.0; // calcula tempo total
    printf("Tempo Total: %.6f s\n", tempo_total);
    printf("============================================================================\n");

    shmdt(n);   // libera memoria
    shmctl(segmento, IPC_RMID, 0);

    return 0;
}