//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab3_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define TRUE 1

int main() {
    char comando_completo[100]; //toda a linha de comando
    char *parametros[10]; // vetor de parametros
    int status;

    while (TRUE) { //loop eterno
        
        printf("minha_shell> "); // type_prompt() - imprime isso na tela

        if (fgets(comando_completo, sizeof(comando_completo), stdin) == NULL){ // se o comando der um erro
            break; // sai
        }
        
        comando_completo[strcspn(comando_completo, "\n")] = 0; // limpa o enter

        int i = 0;

        parametros[i] = strtok(comando_completo, " "); // salva o comando no primeiro index 

        while (parametros[i] != NULL) { // salva os parametros nos indices a seguir
            parametros[++i] = strtok(NULL, " ");
        }

        if (parametros[0] == NULL){ // se comando eh vazio
            continue; // ignora
        }
        
        if (strcmp(parametros[0], "exit") == 0){ // se comando eh sair
            break; // sai
        }
        
        if (fork() != 0) {  //cria o processo filho e verifica se eh pai
            //codigo pai
            waitpid(-1, &status, 0); // espera os filhos terminarem
            
        } else {
            //codigo filho

            if (execvp(parametros[0], parametros) == -1) {// substitui o codigo atual do filho pelo codigo do comando passado pelo comando (index 0 do vetor)
                perror("Erro ao executar"); //erro se o comando nao existir
            }
            exit(EXIT_FAILURE); // sai caso tenha erro de execucao
        }
    }

    return 0;
}