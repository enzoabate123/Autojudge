//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab6_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>

//funcao auxiliar para saber qual processo esta executando
void processo_filho(const char* nome) {
    while(1) {
        printf("Processo %s executando...\n", nome);
        sleep(1); //sleep simulado execucao do processo
    }
}

int main(void){
    pid_t p1, p2, p3;
    struct timeval T;
    
    //ciação dos processos
    if ((p1 = fork()) == 0) {
        printf("Criando processo filho 1...\n");
        processo_filho("P1");
        exit(0);
    }
    
    if ((p2 = fork()) == 0) {
        printf("Criando processo filho 2...\n");
        processo_filho("P2");
        exit(0);
    }
    
    if ((p3 = fork()) == 0) {
        printf("Criando processo filho 3...\n");
        processo_filho("P3");
        exit(0);
    }

    //pausa todos os processos dps de criar
    kill(p1, SIGSTOP);
    kill(p2, SIGSTOP);
    kill(p3, SIGSTOP);

    printf("Processos criados.\n");

    int estado_atual = -1; //variavel que escolhe o processo que vai rodar

    while(1) {
        gettimeofday(&T, NULL); //salva o tempo atual no struct T
        
        int t = T.tv_sec % 60; //calcula o segundo atual
        int novo_estado = -1;

        if (t >= 5 && t < 25) {
            novo_estado = 1; // Estado 1: P1 roda
        } 
        else if (t >= 45 && t < 60) {
            novo_estado = 2; // Estado 2: P2 roda
        } 
        else {
            novo_estado = 3; // Se não for nenhum desses, P3 roda
        }

        if (novo_estado != estado_atual) {
            printf("\n--- Troca de Processo ---\n", t);
            
            //pausa todos processos
            kill(p1, SIGSTOP);
            kill(p2, SIGSTOP);
            kill(p3, SIGSTOP);

            //acorda apenas o processo correspondente ao novo estado
            if (novo_estado == 3) {
                printf("P3 ativado.\n");
                kill(p3, SIGCONT);
            } 
            else if (novo_estado == 1) {
                printf("P1 ativado.\n");
                kill(p1, SIGCONT);
            } 
            else if (novo_estado == 2) {
                printf("P2 ativado.\n");
                kill(p2, SIGCONT);
            }
            
            estado_atual = novo_estado; //atualiza o estado

        }

        usleep(100000); 
    }

    return 0;
}

