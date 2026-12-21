
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 20

struct emp
{
    int no;
    char name[30], dept[30], desig[30];
    struct emp *next;
};

struct emp *table[SIZE] = {NULL};

int main()
{
    int ch, no, found, i;
    char dept[30];

    struct emp *e, *prev;

    while (1)
    {
        printf("\n1. Add");
        printf("\n2. Search");
        printf("\n3. Delete");
        printf("\n4. Display by Department");
        printf("\n5. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        if (ch == 5)
            break;

        if (ch == 1)
        {
            printf("Enter employee number: ");
            scanf("%d", &no);

            e = table[no % SIZE];

            while (e != NULL && e->no != no)
                e = e->next;

            if (e != NULL)
            {
                printf("Duplicate employee number!\n");
                continue;
            }

            e = (struct emp *)malloc(sizeof(struct emp));

            if (e == NULL)
            {
                printf("Memory allocation failed!\n");
                continue;
            }

            e->no = no;

            printf("Enter name: ");
            scanf("%29s", e->name);

            printf("Enter designation: ");
            scanf("%29s", e->desig);

            printf("Enter department: ");
            scanf("%29s", e->dept);

            e->next = table[no % SIZE];
            table[no % SIZE] = e;

            printf("Added successfully!\n");
        }

        else if (ch == 2 || ch == 3)
        {
            printf("Enter employee number: ");
            scanf("%d", &no);

            prev = NULL;
            e = table[no % SIZE];

            while (e != NULL && e->no != no)
            {
                prev = e;
                e = e->next;
            }

            if (ch == 2)
            {
                if (e == NULL)
                    printf("Not found.\n");
                else
                    printf("No: %d\nName: %s\nDesignation: %s\nDepartment: %s\n",
                           e->no, e->name, e->desig, e->dept);
            }

            else if (ch == 3)
            {
                if (e == NULL)
                    printf("Not found.\n");
                else
                {
                    if (prev == NULL)
                        table[no % SIZE] = e->next;
                    else
                        prev->next = e->next;

                    free(e);
                    printf("Deleted successfully!\n");
                }
            }
        }

        else if (ch == 4)
        {
            printf("Enter Department: ");
            scanf("%29s", dept);

            found = 0;

            for (i = 0; i < SIZE; i++)
            {
                for (e = table[i]; e != NULL; e = e->next)
                {
                    if (strcmp(e->dept, dept) == 0)
                    {
                        printf("\nNo: %d", e->no);
                        printf("\nName: %s", e->name);
                        printf("\nDesignation: %s\n", e->desig);

                        found = 1;
                    }
                }
            }

            if (!found)
                printf("No employees found.\n");
        }

        else
        {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
