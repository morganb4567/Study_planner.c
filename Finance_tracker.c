#include <stdio.h>
#include <string.h>

#define MAX 100

// Transaction structure
typedef struct {
    char type[10];       // "income" or "expense"
    char category[20];
    float amount;
} Transaction;

Transaction list[MAX];
int count = 0;
float budgetGoal = 0;

// User authentication (very simple)
int login() {
    char user[20], pass[20];

    printf("=== Login ===\n");
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);

    if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0) {
        printf("Login successful!\n\n");
        return 1;
    }
    printf("Invalid credentials.\n");
    return 0;
}

void addTransaction() {
    if (count >= MAX) return;

    printf("Enter type (income/expense): ");
    scanf("%s", list[count].type);

    printf("Enter category: ");
    scanf("%s", list[count].category);

    printf("Enter amount: ");
    scanf("%f", &list[count].amount);

    count++;
    printf("Transaction added!\n\n");
}

void viewTransactions() {
    printf("\n=== All Transactions ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | %s | $%.2f\n", i+1, list[i].type, list[i].category, list[i].amount);
    }
    printf("\n");
}

void deleteTransaction() {
    int index;
    viewTransactions();
    printf("Enter transaction number to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > count) return;

    for (int i = index - 1; i < count - 1; i++) {
        list[i] = list[i + 1];
    }
    count--;
    printf("Transaction removed!\n\n");
}

void monthlyReport() {
    float income = 0, expense = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].type, "income") == 0)
            income += list[i].amount;
        else
            expense += list[i].amount;
    }

    printf("\n=== Monthly Report ===\n");
    printf("Total Income:  $%.2f\n", income);
    printf("Total Expenses: $%.2f\n", expense);
    printf("Savings:        $%.2f\n", income - expense);

    if (budgetGoal > 0) {
        printf("Budget Goal:    $%.2f\n", budgetGoal);
        if (expense <= budgetGoal)
            printf("Status: On track!\n");
        else
            printf("Status: Over budget!\n");
    }
    printf("\n");
}

void exportData() {
    FILE *file = fopen("finance_export.csv", "w");
    fprintf(file, "Type,Category,Amount\n");

    for (int i = 0; i < count; i++)
        fprintf(file, "%s,%s,%.2f\n", list[i].type, list[i].category, list[i].amount);

    fclose(file);
    printf("Data exported to finance_export.csv\n\n");
}

int main() {
    int choice;

    if (!login()) return 0;

    while (1) {
        printf("=== Personal Finance Tracker ===\n");
        printf("1. Add Transaction\n");
        printf("2. View Transactions\n");
        printf("3. Delete Transaction\n");
        printf("4. Monthly Report\n");
        printf("5. Set Budget Goal\n");
        printf("6. Export Data\n");
        printf("7. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTransaction(); break;
            case 2: viewTransactions(); break;
            case 3: deleteTransaction(); break;
            case 4: monthlyReport(); break;
            case 5:
                printf("Enter new budget goal: ");
                scanf("%f", &budgetGoal);
                printf("Budget goal set!\n\n");
                break;
            case 6: exportData(); break;
            case 7: return 0;
            default: printf("Invalid choice.\n");
        }
    }
}
