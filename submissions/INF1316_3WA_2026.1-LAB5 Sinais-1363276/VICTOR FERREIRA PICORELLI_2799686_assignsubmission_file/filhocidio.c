#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    pid_t pid, r;
    int status;

    pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        printf("Filho: pid=%d, pai=%d\n", getpid(), getppid());

        char *args[] = {"sleep", "15", NULL};
        execvp(args[0], args);

        perror("execvp");
        exit(1);
    }
    else
    {
        printf("Pai: pid=%d, filho=%d\n", getpid(), pid);

        sleep(5);

        r = waitpid(pid, &status, WNOHANG);

        if (r == 0)
        {
            printf("Pai: filho ainda esta executando. Vou matar o filho.\n");
            kill(pid, SIGKILL);
            wait(NULL);
            printf("Pai: filho foi finalizado.\n");
        }
        else
        {
            printf("Pai: filho ja terminou antes dos 5 segundos.\n");
        }
    }

    return 0;
}