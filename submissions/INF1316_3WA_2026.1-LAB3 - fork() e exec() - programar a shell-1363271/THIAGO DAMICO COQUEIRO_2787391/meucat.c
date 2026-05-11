#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  if (argc > 1) {
    for (int i = 1; i < argc; i++) {
      FILE *arq = fopen(argv[i], "r");
      if (arq == NULL) {
        perror(argv[i]);
        continue;
      }

      int ch;
      while ((ch = fgetc(arq)) != EOF) {
        putchar(ch);
      }
      fclose(arq);
    }
  }

  return 0;
}
