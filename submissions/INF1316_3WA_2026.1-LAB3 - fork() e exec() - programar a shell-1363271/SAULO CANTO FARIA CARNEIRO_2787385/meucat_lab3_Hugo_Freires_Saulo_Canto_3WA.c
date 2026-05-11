//lab_nome_sobrenome_nomedupla_sobrenome_turma
//lab3_Hugo_Freires_Saulo_Canto_3WA

//Aluno: Hugo da Silva Freires 
//Matricula: 2321223

//Aluno: Saulo Canto Faria Carneiro
//Matricula: 2320940

#include <stdio.h>

int main(int argc, char *argv[]) { //argc = quantas palavras - *argv[] = vetor de ponteiros para o inicio de cada palavra
   
    if (argc < 2){
        printf("ERRO: Nao foram passados arquivos como parametros!");
        return 0;
    }
    
    for (int i = 1; i < argc; i++) { // pula o item em 0, eh o comando. Executa o loop para cada parametro (cada arquivo)

        FILE *arq = fopen(argv[i], "r"); //abre o arquivo

        if (arq == NULL) { // erro ao abrir o arquivo
            printf("Erro ao abrir %s\n", argv[i]); 
            continue;
        }

        int c; // variavel que mantem o ultimo char lido obs: int para ler o eof sem problema

        while ((c = fgetc(arq)) != EOF) { //enquanto o char atual do arquivo nao for o final de arquivo (-1)
            putchar(c); //imprime na tela o char atual
        }

        fclose(arq);

    }

    return 0;
}