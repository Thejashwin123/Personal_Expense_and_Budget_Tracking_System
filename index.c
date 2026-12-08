
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure declarations
struct Category {
    char categoryName[30];
    float total;
};

union Payment {
    char cardNumber[30];
    char upiReference[30];
};

struct Expense {
    int id;
    char date[20];
    char description[50];
    char category[30];
    float amount;
    int paymentType;
    union Payment payment;
};

struct Budget {
    float monthlyBudget;
};

// Global and extern storage class
float sharedBudget = 5000.0;
extern float sharedBudget;

// Function declarations
void addExpense();
void calculateTotal(struct Expense *e, int count);
void checkBudget();
void generateReport(struct Expense *e, int count);
void viewExpenses();
void saveExpense(struct Expense e);

// Arrays
struct Expense expenses[100];
struct Category categories[10];

struct Budget budget;

// Static storage class
static int expenseCount = 0;

// Function to add expense
void addExpense() {
    struct Expense *e = &expenses[expenseCount];

    if (expenseCount >= 100) {
        printf("\nExpense storage is full!\n");
        return;
    }

    e->id = expenseCount + 1;

    printf("\nEnter Date (DD-MM-YYYY): ");
    scanf("%19s", e->date);

    printf("Enter Description: ");
    scanf(" %49[^\n]", e->description);

    printf("Enter Category: ");
    scanf("%29s", e->category);

    printf("Enter Amount: ");
    scanf("%f", &e->amount);

    printf("\nPayment Method:\n");
    printf("1. Cash\n");
    printf("2. Card\n");
    printf("3. UPI\n");
    printf("Enter choice: ");
    scanf("%d", &e->paymentType);

    if (e->paymentType == 2) {
        printf("Enter Card Reference: ");
        scanf("%29s", e->payment.cardNumber);
    }
    else if (e->paymentType == 3) {
        printf("Enter UPI Reference: ");
        scanf("%29s", e->payment.upiReference);
    }
    else if (e->paymentType != 1) {
        printf("Invalid payment method!\n");
        return;
    }

    saveExpense(*e);

    expenseCount++;

    printf("\nExpense Added Successfully!\n");
}

// Save expenses using file pointer
void saveExpense(struct Expense e) {
    FILE *fp;

    fp = fopen("expenses.dat", "ab");

    if (fp == NULL) {
        printf("File opening error!\n");
        return;
    }

    fwrite(&e, sizeof(struct Expense), 1, fp);
    fclose(fp);
}

// Calculate total expenses using pointer
void calculateTotal(struct Expense *e, int count) {
    auto float total = 0;

    register int i;

    for (i = 0; i < count; i++) {
        total += (e + i)->amount;
    }

    printf("\nTotal Expenses = Rs. %.2f\n", total);
}

// Check monthly budget
void checkBudget() {
    float total = 0;

    int i;

    for (i = 0; i < expenseCount; i++) {
        total += expenses[i].amount;
    }

    printf("\nMonthly Budget = Rs. %.2f\n", sharedBudget);
    printf("Total Expenses = Rs. %.2f\n", total);

    if (total > sharedBudget) {
        printf("Budget Exceeded by Rs. %.2f\n",
               total - sharedBudget);
    }
    else {
        printf("Remaining Budget = Rs. %.2f\n",
               sharedBudget - total);
    }
}

// View all expenses
void viewExpenses() {
    int i;

    if (expenseCount == 0) {
        printf("\nNo expenses recorded!\n");
        return;
    }

    printf("\n========== EXPENSE DETAILS ==========\n");

    for (i = 0; i < expenseCount; i++) {
        printf("\nID: %d", expenses[i].id);
        printf("\nDate: %s", expenses[i].date);
        printf("\nDescription: %s", expenses[i].description);
        printf("\nCategory: %s", expenses[i].category);
        printf("\nAmount: Rs. %.2f", expenses[i].amount);

        if (expenses[i].paymentType == 1)
            printf("\nPayment: Cash");

        else if (expenses[i].paymentType == 2)
            printf("\nPayment: Card (%s)",
                   expenses[i].payment.cardNumber);

        else
            printf("\nPayment: UPI (%s)",
                   expenses[i].payment.upiReference);

        printf("\n-------------------------------------\n");
    }
}

// Generate expense report
void generateReport(struct Expense *e, int count) {
    float total = 0;

    int i, j;

    printf("\n========== EXPENSE REPORT ==========\n");

    for (i = 0; i < count; i++) {
        total += (e + i)->amount;
    }

    printf("Number of Expenses: %d\n", count);
    printf("Total Expenses: Rs. %.2f\n", total);
    printf("Monthly Budget: Rs. %.2f\n", sharedBudget);
    printf("Savings / Remaining Budget: Rs. %.2f\n",
           sharedBudget - total);

    printf("\nCategory-wise Expenses:\n");

    // Initialize category array
    for (i = 0; i < 10; i++) {
        categories[i].categoryName[0] = '\0';
        categories[i].total = 0;
    }

    int categoryCount = 0;

    for (i = 0; i < count; i++) {
        int found = 0;

        for (j = 0; j < categoryCount; j++) {
            if (strcmp(categories[j].categoryName,
                       (e + i)->category) == 0) {
                categories[j].total += (e + i)->amount;
                found = 1;
                break;
            }
        }

        if (!found && categoryCount < 10) {
            strcpy(categories[categoryCount].categoryName,
                   (e + i)->category);

            categories[categoryCount].total =
                (e + i)->amount;

            categoryCount++;
        }
    }

    for (i = 0; i < categoryCount; i++) {
        printf("%s : Rs. %.2f\n",
               categories[i].categoryName,
               categories[i].total);
    }

    printf("====================================\n");
}

// Main function
int main() {
    int choice;

    // Initialize budget
    budget.monthlyBudget = sharedBudget;

    // Load previously saved expenses
    FILE *fp = fopen("expenses.dat", "rb");

    if (fp != NULL) {
        while (expenseCount < 100 &&
               fread(&expenses[expenseCount],
                     sizeof(struct Expense), 1, fp) == 1) {
            expenseCount++;
        }

        fclose(fp);
    }

    do {
        printf("\n\n====================================");
        printf("\n PERSONAL EXPENSE AND BUDGET SYSTEM");
        printf("\n====================================");
        printf("\n1. Add Expense");
        printf("\n2. View All Expenses");
        printf("\n3. Calculate Total Expenses");
        printf("\n4. Set Monthly Budget");
        printf("\n5. Check Budget");
        printf("\n6. Generate Expense Report");
        printf("\n7. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {

            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                calculateTotal(expenses, expenseCount);
                break;

            case 4:
                printf("Enter Monthly Budget: ");
                scanf("%f", &sharedBudget);
                budget.monthlyBudget = sharedBudget;
                printf("Budget Updated Successfully!\n");
                break;

            case 5:
                checkBudget();
                break;

            case 6:
                generateReport(expenses, expenseCount);
                break;

            case 7:
                printf("\nThank you for using Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    return 0;
}

