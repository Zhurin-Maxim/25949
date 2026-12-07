#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void printUID()
{
    printf("Real UID: %ld\n", (long)getuid());
    printf("Effective UID: %ld\n", (long)geteuid());
}

void checkFile()
{
    FILE *file = fopen("data.txt", "r");

    if (file == NULL)
    {
        perror("Cannot open data.txt");
    }
    else
    {
        printf("File opened successfully\n");
        fclose(file);
    }
}

int main(void)
{
    printf("Before setuid:\n");
    printUID();
    checkFile();

    if (setuid(getuid()) == -1)
    {
        perror("setuid");
        return 1;
    }

    printf("\nAfter setuid:\n");
    printUID();
    checkFile();

    return 0;
}