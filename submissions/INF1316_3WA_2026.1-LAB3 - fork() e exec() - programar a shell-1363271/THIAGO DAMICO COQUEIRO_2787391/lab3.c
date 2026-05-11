#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void type_prompt() { printf("$"); }

void read_command(char **command, char *parameters[]) {
  char *buffer = (char *)malloc(256 * sizeof(char));

  scanf(" %255[^\n]", buffer);

  char word[40];
  int offset;
  char *src = buffer;
  int i;
  for (i = 0; sscanf(src, " %39[^ ]%n", word, &offset) == 1; i++) {
    parameters[i] = (char *)malloc(40 * sizeof(char));
    strcpy(parameters[i], word);
    src += offset;
  }
  parameters[i] = NULL;

  *command = (char *)malloc(43 * sizeof(char));
  if (strcmp(parameters[0], "meucat") == 0 ||
      strcmp(parameters[0], "meuecho") == 0) {
    strcat(*command, "./");
  }
  strcat(*command, parameters[0]);
  free(buffer);
}

int main(int argc, char *argv[]) {
  char *command, *parameters[256];
  for (int i = 0; i < 256; i++) {
    parameters[i] = NULL;
  }
  int status;

  while (1) {
    type_prompt();
    read_command(&command, parameters);

    if (fork() != 0) {
      waitpid(-1, &status, 0);
    } else {
      // execve mas que procura o path automaticamente para poder usar ls
      execvp(command, parameters);
    }
  }

  free(command);
  for (int i = 0; i < 256; i++) {
    free(parameters[i]);
  }
  return 0;
}
