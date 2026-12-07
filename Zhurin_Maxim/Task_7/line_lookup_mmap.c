#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>

struct Line
{
    size_t offset;
    size_t length;
};

static char *data;
static size_t fileSize;

void alarmHandler(int sig)
{
    (void)sig;

    const char message[] = "\nTime is up! File contents:\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);

    size_t total = 0;

    while (total < fileSize)
    {
        ssize_t n = write(STDOUT_FILENO,
                          data + total,
                          fileSize - total);

        if (n <= 0)
        {
            _exit(1);
        }

        total += n;
    }

    munmap(data, fileSize);
    _exit(0);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    struct stat info;

    if (fstat(fd, &info) == -1)
    {
        perror("fstat");
        close(fd);
        return 1;
    }

    fileSize = info.st_size;

    if (fileSize == 0)
    {
        printf("File is empty\n");
        close(fd);
        return 0;
    }

    data = mmap(NULL, fileSize,
                PROT_READ, MAP_PRIVATE, fd, 0);

    close(fd);

    if (data == MAP_FAILED)
    {
        perror("mmap");
        return 1;
    }

    struct Line *table = NULL;

    int count = 0;
    size_t start = 0;

    for (size_t i = 0; i < fileSize; i++)
    {
        if (data[i] == '\n' || i == fileSize - 1)
        {
            struct Line *temp = realloc(
                table,
                (count + 1) * sizeof(struct Line));

            if (temp == NULL)
            {
                free(table);
                munmap(data, fileSize);
                return 1;
            }

            table = temp;
            table[count].offset = start;
            table[count].length = i + 1 - start;

            count++;
            start = i + 1;
        }
    }

    printf("Line table:\n");

    for (int i = 0; i < count; i++)
    {
        printf("Line %d: offset = %zu, length = %zu\n",
               i + 1,
               table[i].offset,
               table[i].length);
    }

    if (signal(SIGALRM, alarmHandler) == SIG_ERR)
    {
        perror("signal");
        free(table);
        munmap(data, fileSize);
        return 1;
    }

    int number;

    while (1)
    {
        printf("\nEnter line number (5 seconds): ");
        fflush(stdout);

        alarm(5);
        int input = scanf("%d", &number);
        alarm(0);

        if (input != 1 || number == 0)
        {
            break;
        }

        if (number < 1 || number > count)
        {
            printf("Invalid line number\n");
            continue;
        }

        struct Line line = table[number - 1];

        fwrite(data + line.offset,
               1, line.length, stdout);

        if (data[line.offset + line.length - 1] != '\n')
        {
            printf("\n");
        }
    }

    free(table);
    munmap(data, fileSize);

    return 0;
}