#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

extern char **environ;

struct Option
{
    int type;
    char *arg;
};

void printLimit(int resource)
{
    struct rlimit limit;

    if (getrlimit(resource, &limit) == -1)
    {
        perror("getrlimit");
        return;
    }

    if (limit.rlim_cur == RLIM_INFINITY)
        printf("unlimited\n");
    else
        printf("%llu\n",
               (unsigned long long)limit.rlim_cur);
}

void changeLimit(int resource, char *arg)
{
    struct rlimit limit;
    char *end;

    errno = 0;
    long value = strtol(arg, &end, 10);

    if (errno != 0 || end == arg ||
        *end != '\0' || value < 0)
    {
        fprintf(stderr, "Invalid limit: %s\n", arg);
        return;
    }

    if (getrlimit(resource, &limit) == -1)
    {
        perror("getrlimit");
        return;
    }

    limit.rlim_cur = (rlim_t)value;

    if (setrlimit(resource, &limit) == -1)
        perror("setrlimit");
    else
        printf("New limit: %ld\n", value);
}

int main(int argc, char *argv[])
{
    struct Option *options;
    int count = 0;
    int opt;
    char path[PATH_MAX];

    options = calloc(1, sizeof(struct Option));

    if (options == NULL)
        return 1;

    while ((opt = getopt(argc, argv,
                        "ispuU:cC:dvV:")) != -1)
    {
        if (opt == '?')
        {
            free(options);
            return 1;
        }

        struct Option *temp = realloc(
            options,
            (count + 1) * sizeof(struct Option)
        );

        if (temp == NULL)
        {
            free(options);
            return 1;
        }

        options = temp;
        options[count].type = opt;
        options[count].arg = optarg;
        count++;
    }

    for (int i = count - 1; i >= 0; i--)
    {
        switch (options[i].type)
        {
            case 'i':
                printf("UID: %ld, EUID: %ld\n",
                       (long)getuid(),
                       (long)geteuid());

                printf("GID: %ld, EGID: %ld\n",
                       (long)getgid(),
                       (long)getegid());
                break;

            case 's':
                if (setpgid(0, 0) == -1)
                    perror("setpgid");
                else
                    printf("Process is group leader\n");
                break;

            case 'p':
                printf("PID: %ld\n", (long)getpid());
                printf("PPID: %ld\n", (long)getppid());
                printf("PGID: %ld\n", (long)getpgrp());
                break;

            case 'u':
                printf("Ulimit: ");
                printLimit(RLIMIT_NOFILE);
                break;

            case 'U':
                changeLimit(RLIMIT_NOFILE,
                            options[i].arg);
                break;

            case 'c':
                printf("Core file limit: ");
                printLimit(RLIMIT_CORE);
                break;

            case 'C':
                changeLimit(RLIMIT_CORE,
                            options[i].arg);
                break;

            case 'd':
                if (getcwd(path, sizeof(path)) != NULL)
                    printf("Directory: %s\n", path);
                else
                    perror("getcwd");
                break;

            case 'v':
                for (int j = 0; environ[j] != NULL; j++)
                    printf("%s\n", environ[j]);
                break;

            case 'V':
                if (strchr(options[i].arg, '=') == NULL ||
                    options[i].arg[0] == '=')
                    printf("Use name=value\n");
                else if (putenv(options[i].arg) != 0)
                    perror("putenv");
                break;
        }
    }

    free(options);

    return 0;
}