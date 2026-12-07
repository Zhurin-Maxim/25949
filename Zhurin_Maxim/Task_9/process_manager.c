#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s filename wait/nowait\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[2], "wait") != 0 &&
        strcmp(argv[2], "nowait") != 0)
    {
        printf("Invalid mode\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        printf("[CHILD] PID: %ld\n", (long)getpid());
        fflush(stdout);

        execlp("cat", "cat", argv[1], (char *)NULL);

        perror("execlp");
        _exit(1);
    }

    printf("[PARENT] PID: %ld\n", (long)getpid());
    printf("[PARENT] Child PID: %ld\n", (long)pid);
    printf("[PARENT] Parent is working...\n");
    fflush(stdout);

    if (strcmp(argv[2], "wait") == 0)
    {
        int status;

        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            return 1;
        }

        if (WIFEXITED(status))
        {
            printf("[PARENT] Child exit code: %d\n",
                   WEXITSTATUS(status));
        }
        else
        {
            printf("[PARENT] Child terminated abnormally\n");
        }
    }

    printf("[PARENT] Last line of parent process\n");

    return 0;
}