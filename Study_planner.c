#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct {
    char title[40];
    char due[15];
    int priority;
    int done;
} Assignment;

Assignment list[MAX];
int count = 0;

void addAssignment() {
    printf("Title: ");
    scanf("%s", list[count].title);

    printf("Due date: ");
    scanf("%s", list[count].due);

    printf("Priority (1-5): ");
    scanf("%d", &list[count].priority);

    list[count].done = 0;
    count++;
}

void viewAssignments() {
    printf("\n--- ASSIGNMENTS ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d) %s | Due: %s | Priority: %d | Done: %s\n",
               i,
               list[i].title,
               list[i].due,
               list[i].priority,
               list[i].done ? "Yes" : "No");
    }
}

void markDone() {
    int i;
    printf("Enter assignment index to mark complete: ");
    scanf("%d", &i);

    if (i >= 0 && i < count)
        list[i].done = 1;
    else
        printf("Invalid index.\n");
}

void progress() {
    int doneCount = 0;

    for (int i = 0; i < count; i++)
        if (list[i].done) doneCount++;

    printf("\nProgress: %d/%d assignments completed\n", doneCount, count);
}

int main() {
    int choice;

    while (1) {
        printf("\n1. Add Assignment");
        printf("\n2. View Assignments");
        printf("\n3. Mark Assignment Done");
        printf("\n4. Progress");
        printf("\n5. Exit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: addAssignment(); break;
            case 2: viewAssignments(); break;
            case 3: markDone(); break;
            case 4: progress(); break;
            case 5: return 0;
            default: printf("Invalid choice.\n");
        }
    }
}
