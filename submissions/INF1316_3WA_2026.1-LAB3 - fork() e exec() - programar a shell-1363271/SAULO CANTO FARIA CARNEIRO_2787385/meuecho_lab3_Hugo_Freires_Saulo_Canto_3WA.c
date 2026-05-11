//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab3_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>

int main(int argc, char *argv[]) { //argc = quantas palavras - *argv[] = vetor de ponteiros para o inicio de cada palavra

    for (int i = 1; i < argc; i++) { // pula o item em 0, eh o comando. Executa o loop para cada parametro (cada palavra)
        printf("%s", argv[i]);  //imprime o paramtro da vez na tela
        
        if (i < argc - 1) { // verifica se n eh a ultima palavra. Se nao for, imprime um espaco para separar as palavras
            printf(" ");
        }
    }

    printf("\n"); //quebra de linha

    return 0;
}