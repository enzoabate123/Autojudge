#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void){
  char linha[200];
  char *cmd[10];
  int stts;
  while(1){
    printf("shell>");
    fgets(linha, 200, stdin);
    linha[strcspn(linha, "\n")] = '\0';
    
    if (strcspn(linha, "exit") == 0){
    break;
    }

  cmd[0] = strtok(linha, " ");
  cmd[1] = strtok(NULL, " ");
  cmd[2] = strtok(NULL, " ");
  cmd[3] = NULL;

  if (fork() != 0) {
  waitpid(-1,&stts, 0);
  } 
  else {
  execvp(cmd[0], cmd);
  exit(1);
  }
}
}


