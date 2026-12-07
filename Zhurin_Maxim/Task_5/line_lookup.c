#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

struct Line
{
    off_t offset;
    size_t length;
};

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

    struct Line *table = NULL;
    int count = 0;
    off_t start = 0;
    size_t length = 0;
    char c;
    ssize_t result;

    while ((result = read(fd, &c, 1)) == 1)
    {
        length++;

        if (c == '\n')
        {
            struct Line *temp = realloc(
                table, (count + 1) * sizeof(struct Line));

            if (temp == NULL)
            {
                free(table);
                close(fd);
                return 1;
            }

            table = temp;
            table[count].offset = start;
            table[count].length = length;
            count++;

            start = lseek(fd, 0, SEEK_CUR);
            length = 0;
        }
    }

    if (result == -1)
    {
        perror("read");
        free(table);
        close(fd);
        return 1;
    }

    if (length > 0)
    {
        struct Line *temp = realloc(
            table, (count + 1) * sizeof(struct Line));

        if (temp == NULL)
        {
            free(table);
            close(fd);
            return 1;
        }

        table = temp;
        table[count].offset = start;
        table[count].length = length;
        count++;
    }

    printf("Line table:\n");

    for (int i = 0; i < count; i++)
    {
        printf("Line %d: offset = %lld, length = %zu\n",
               i + 1,
               (long long)table[i].offset,
               table[i].length);
    }

    int number;

    while (1)
    {
        printf("\nEnter line number (0 to exit): ");

        if (scanf("%d", &number) != 1)
        {
            break;
        }

        if (number == 0)
        {
            break;
        }

        if (number < 1 || number > count)
        {
            printf("Invalid line number\n");
            continue;
        }

        struct Line line = table[number - 1];

        char *buffer = malloc(line.length + 1);

        if (buffer == NULL)
        {
            break;
        }

        if (lseek(fd, line.offset, SEEK_SET) == -1)
        {
            perror("lseek");
            free(buffer);
            break;
        }

        size_t total = 0;

        while (total < line.length)
        {
            result = read(fd, buffer + total,
                          line.length - total);

            if (result <= 0)
            {
                break;
            }

            total += result;
        }

        if (total == line.length)
        {
            buffer[total] = '\0';
            printf("%s", buffer);

            if (total > 0 && buffer[total - 1] != '\n')
            {
                printf("\n");
            }
        }
        else
        {
            printf("File reading error\n");
        }

        free(buffer);
    }

    free(table);
    close(fd);

    return 0;
}