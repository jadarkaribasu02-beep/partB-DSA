
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[20], name[50], dept[20];
    int sem;
    struct Student *next;
};

struct Student *head = NULL;

void create() {
    struct Student *newnode, *temp;
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct Student));

        printf("Enter USN, Name, Semester, Department:\n");
        scanf("%s", newnode->usn);
        scanf(" %[^\n]", newnode->name);
        scanf("%d", &newnode->sem);
        scanf("%s", newnode->dept);

        newnode->next = NULL;

        if (head == NULL)
            head = newnode;
        else {
            temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newnode;
        }
    }
}

void display() {
    struct Student *temp = head;

    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    while (temp != NULL) {
        printf("\nUSN: %s\nName: %s\nSemester: %d\nDepartment: %s\n",
               temp->usn, temp->name, temp->sem, temp->dept);
        temp = temp->next;
    }
}

void displaySemester() {
    struct Student *temp = head;
    int sem, found = 0;

    printf("Enter semester: ");
    scanf("%d", &sem);

    while (temp != NULL) {
        if (temp->sem == sem) {
            printf("\n%s %s %d %s\n",
                   temp->usn, temp->name, temp->sem, temp->dept);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found)
        printf("No students found\n");
}

void insertAfterName() {
    struct Student *temp = head, *newnode;
    char name[50];

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    while (temp != NULL && strcmp(temp->name, name) != 0)
        temp = temp->next;

    if (temp == NULL) {
        printf("Student not found\n");
        return;
    }

    newnode = malloc(sizeof(struct Student));

    printf("Enter USN, Name, Semester, Department:\n");
    scanf("%s", newnode->usn);
    scanf(" %[^\n]", newnode->name);
    scanf("%d", &newnode->sem);
    scanf("%s", newnode->dept);

    newnode->next = temp->next;
    temp->next = newnode;
}

void deleteStudent() {
    struct Student *temp = head, *prev = NULL;
    char usn[20];

    printf("Enter USN: ");
    scanf("%s", usn);

    while (temp != NULL && strcmp(temp->usn, usn) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student not found\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Student deleted\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n1.Create\n2.Display\n3.Display by Semester");
        printf("\n4.Insert After Name\n5.Delete by USN\n6.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: displaySemester(); break;
            case 4: insertAfterName(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice\n");
        }
    }
}
