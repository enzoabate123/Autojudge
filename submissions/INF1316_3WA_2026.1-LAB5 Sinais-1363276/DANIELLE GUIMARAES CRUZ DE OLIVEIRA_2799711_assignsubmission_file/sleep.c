#include <stdio.h>
#include <unistd.h>
int loop (void)
{
fprintf(stdout, "indo dormir...\n");
sleep(5);
fprintf(stdout, "Acordei!\n");
return 0;
}