
#include <stdio.h>
 
int main(int argc, char *argv[])
{
    int exit_status = 0;

    if (argc < 2) {
        fprintf(stderr, "usage: %s <file1> [file2 ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (!fp) {
            perror(argv[i]);
            exit_status = 1;
            continue;
        }

        int c;
        while ((c = fgetc(fp)) != EOF)
            putchar(c);
        fclose(fp);
    }
    return exit_status;
}
