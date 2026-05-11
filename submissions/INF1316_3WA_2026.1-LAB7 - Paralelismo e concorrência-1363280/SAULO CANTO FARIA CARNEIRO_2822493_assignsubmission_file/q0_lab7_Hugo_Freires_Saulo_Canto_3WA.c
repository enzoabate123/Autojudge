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
#include <sys/time.h> 

#define TAM_VETOR 10000 
#define NUM_IRMAOS 10 
#define VALOR_ESPERADO_FILHO 12

int main(void){
    int n[TAM_VETOR];
    struct timeval t_start, t_end;
    
    for(int i = 0; i < TAM_VETOR; i++){
        n[i] = 5;
    }

    gettimeofday(&t_start, NULL);  // comeca timer

    printf("\n================ RELATÓRIO FINAL (PAI - SEM MEMÓRIA COMPARTILHADA) ================\n");

    for (int i = 0; i < NUM_IRMAOS; i++){
        if (fork() == 0){

            struct timeval start, end;
            gettimeofday(&start, NULL);    //comeca timer processo

            for(int j = 0; j < TAM_VETOR; j++){
                n[j] = (n[j] * 2) + 2;
                //printf("[Filho %d] Posicao %d: %d\n", i + 1, j, n[j]);
            }

            gettimeofday(&end, NULL); // termina timer processo
            
            double segundos = (double)(end.tv_sec - start.tv_sec);
            double microsegundos = (double)(end.tv_usec - start.tv_usec);
            double tempo_proc = segundos + (microsegundos / 1000000.0); // calcula tempo processo

            int sucesso_filho = 1;
            for (int j = 0; j < TAM_VETOR; j++){ // verifica se algum valor do vetor esta diferente
                if (n[j] != VALOR_ESPERADO_FILHO){ 
                    sucesso_filho = 0;
                    break; 
                }
            }

            printf("Irmao %d (PID %d) - Tempo: %.6f s | Status: ", i + 1, getpid(), tempo_proc);

            if(sucesso_filho){
                printf("OK (Vetor = 12)\n");
            } else {
                printf("ERRO (Vetor inconsistente)\n");
            }
            exit(0);
        }
    }

    for(int i = 0; i < NUM_IRMAOS; i++){
        wait(NULL); // espera processos terminarem
    } 

    gettimeofday(&t_end, NULL);  // finaliza timer total
        

    double tempo_total = (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_usec - t_start.tv_usec) / 1000000.0; // calcula duracao total
    printf("Tempo Total %.6f s\n", tempo_total);
    printf("===================================================================================\n");

    return 0;
}