/* sleep5.c - programa filho que dorme 5 segundos */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    fprintf(stdout, "indo dormir...\n");
    sleep(5);
    fprintf(stdout, "Acordei!\n");
    return 0;
}
