#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char *data;
    struct Node *next;
};

void freeList(struct Node *head)
{
    while (head != NULL)
    {
        struct Node *next = head->next;
        free(head->data);
        free(head);
        head = next;
    }
}

int main(void)
{
    char buffer[1024];

    struct Node *head = NULL;
    struct Node *tail = NULL;

    printf("Enter strings (dot to stop):\n");

    while (fgets(buffer, sizeof(buffer), stdin) != NULL)
    {
        if (buffer[0] == '.')
        {
            break;
        }

        struct Node *node = malloc(sizeof(struct Node));

        if (node == NULL)
        {
            freeList(head);
            return 1;
        }

        node->data = malloc(strlen(buffer) + 1);

        if (node->data == NULL)
        {
            free(node);
            freeList(head);
            return 1;
        }

        strcpy(node->data, buffer);
        node->next = NULL;

        if (head == NULL)
        {
            head = node;
        }
        else
        {
            tail->next = node;
        }

        tail = node;
    }

    printf("\nList of strings:\n");

    struct Node *current = head;

    while (current != NULL)
    {
        printf("%s", current->data);
        current = current->next;
    }

    freeList(head);

    return 0;
}