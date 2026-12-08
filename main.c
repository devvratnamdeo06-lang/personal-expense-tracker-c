#include <stdio.h>
#include <math.h>
#include <string.h>
struct Expense
{
    int id;
    char date[11];
    char category[30];
    char description[100];
    float amount;
};
struct Category
{
    char name[30];
    double total;
};
void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}
int validDate(const char *date)
{
    int day, month, year;
    if (strlen(date) != 10 ||
        date[2] != '/' || date[5] != '/')
    {
        return 0;
    }
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
            continue;
        if (date[i] < '0' || date[i] > '9')
            return 0;
    }
    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3)
    {
        return 0;
    }
    if (year < 1 || month < 1 || month > 12)
    {
        return 0;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0))
    {
        days[1] = 29;
    }
    return day >= 1 && day <= days[month - 1];
}
int generateId(void)
{
    struct Expense e;
    int maxId = 0;
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        return 1;
    }
    while (fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount) == 5)
    {
        if (e.id > maxId)
        {
            maxId = e.id;
        }
    }
    fclose(fp);
    return maxId + 1;
}
void addExpense(void)
{
    struct Expense e;
    e.id = generateId();
    printf("Expense ID: %d\n", e.id);
    printf("Enter expense date(DD/MM/YYYY): \n");
    if (scanf(" %10[^\n]", e.date) != 1)
    {
        clearInput();
        return;
    }
    int next = getchar();
    if (next != '\n' || !validDate(e.date))
    {
        if (next != '\n' && next != EOF)
            clearInput();
        printf("Invalid date.\n");
        return;
    }
    printf("Enter expense category: \n");
    if (scanf(" %29[^\n]", e.category) != 1)
    {
        clearInput();
        return;
    }
    clearInput();
    printf("Enter expense description: ");
    if (scanf(" %99[^\n]", e.description) != 1)
    {
        clearInput();
        return;
    }
    clearInput();
    if (strchr(e.category, ',') != NULL ||
        strchr(e.description, ',') != NULL)
    {
        printf("Commas are not allowed in category or description.\n");
        return;
    }
    while (1)
    {
        printf("Enter expense amount: ");
        if (scanf("%f", &e.amount) == 1 && e.amount > 0 && isfinite(e.amount))
        {
            clearInput();
            break;
        }
        printf("Invalid amount! Enter a positive number.\n");
        clearInput();
    }
    printf("\n----- EXPENSE DETAILS -----\n");
    printf("ID: %d\n", e.id);
    printf("Date: %s\n", e.date);
    printf("Category: %s\n", e.category);
    printf("Description: %s\n", e.description);
    printf("Amount: Rs. %.2f\n", e.amount);
    FILE *fp = fopen("expenses.csv", "a");
    if (fp == NULL)
    {
        perror("Unable to open expenses file");
        return;
    }
    if (fprintf(fp, "%d,%s,%s,%s,%.2f\n", e.id, e.date, e.category, e.description, e.amount) < 0)
    {
        printf("Error writing expense.\n");
        fclose(fp);
        return;
    }
    if (fclose(fp) != 0)
    {
        printf("Error saving expense.\n");
        return;
    }
    printf("Expense saved successfully!\n");
}
void viewExpense(void)
{
    struct Expense e;
    int count = 0;
    int result;
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open expenses file.\n");
        return;
    }
    printf("\n==================== EXPENSE RECORDS ====================\n\n");
    printf("%-5s %-12s %-15s %-25s %10s\n", "ID", "Date", "Category", "Description", "Amount(Rs)");
    printf("-----------------------------------------------------------------------\n");
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        printf("%-5d %-12s %-15.15s %-25.25s %10.2f\n", e.id, e.date, e.category, e.description, e.amount);
        count++;
    }
    printf("-----------------------------------------------------------------------\n");
    if (result != EOF || ferror(fp))
    {
        printf("Error reading expense records.\n");
    }
    printf("Total records displayed: %d\n", count);
    if (count == 0 && result == EOF && !ferror(fp))
    {
        printf("No expenses found.\n");
    }
    fclose(fp);
}
void searchExpense(void)
{
    struct Expense e;
    int searchId;
    int found = 0;
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open expenses file.\n");
        return;
    }
    printf("Enter expense you want to search:\n");
    if (scanf("%d", &searchId) != 1)
    {
        printf("Invalid ID.\n");
        fclose(fp);
        return;
    }
    while (fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount) == 5)
    {
        if (e.id == searchId)
        {
            printf("\n====Expense found====\n");
            printf("ID: %d\n", e.id);
            printf("Date: %s\n", e.date);
            printf("Category: %s\n", e.category);
            printf("Description: %s\n", e.description);
            printf("Amount: Rs. %.2f\n", e.amount);
            printf("-----------------------------\n");
            found = 1;
            break;
        }
    }
    if (found == 0)
    {
        printf("Expense not found.\n");
    }
    fclose(fp);
}
void deleteExpense(void)
{
    struct Expense e;
    int deleteId;
    int found = 0;
    int result;
    printf("Enter ID to delete: ");
    if (scanf("%d", &deleteId) != 1)
    {
        printf("Invalid ID.\n");
        return;
    }
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        perror("Unable to open expenses file");
        return;
    }
    FILE *temp = fopen("temp.csv", "w");
    if (temp == NULL)
    {
        printf("Unable to create temporary file.\n");
        fclose(fp);
        return;
    }
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        if (e.id == deleteId)
        {
            found = 1;
        }
        else
        {
            fprintf(temp, "%d,%s,%s,%s,%.2f\n", e.id, e.date, e.category, e.description, e.amount);
        }
    }
    int readError = ferror(fp);
    int writeError = ferror(temp);
    fclose(fp);
    if (fclose(temp) != 0)
    {
        writeError = 1;
    }
    if (result != EOF || readError || writeError)
    {
        remove("temp.csv");
        printf("File error. Original data preserved.\n");
        return;
    }
    if (found == 1)
    {
        if (rename("temp.csv", "expenses.csv") == 0)
        {
            printf("Expense deleted successfully!\n");
        }
        else
        {
            perror("Unable to replace file");
        }
    }
    else
    {
        remove("temp.csv");
        printf("Expense not found.\n");
    }
}
void totalExpenses(void)
{
    struct Expense e;
    int count = 0;
    int result;
    double total = 0;
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        perror("Unable to open expenses file");
        return;
    }
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        total += e.amount;
        count++;
    }
    if (result != EOF || ferror(fp))
    {
        printf("Error reading expenses.\n");
        fclose(fp);
        return;
    }
    fclose(fp);
    printf("\n===== EXPENSE SUMMARY =====\n");
    printf("Number of expenses: %d\n", count);
    printf("Total expenses: Rs. %.2f\n", total);
    if (count > 0)
    {
        printf("Average expense: Rs. %.2f\n", total / count);
    }
}
void categoryreport(void)
{
    struct Expense e;
    struct Category categories[100];
    int count = 0;
    int found;
    int result;
    double grandTotal = 0;
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open expenses file.\n");
        return;
    }
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        found = 0;
        for (int i = 0; i < count; i++)
        {
            if (strcmp(categories[i].name, e.category) == 0)
            {
                categories[i].total += e.amount;
                found = 1;
                break;
            }
        }
        if (found == 0)
        {
            if (count >= 100)
            {
                printf("Too many categories.\n");
                fclose(fp);
                return;
            }
            strcpy(categories[count].name, e.category);
            categories[count].total = e.amount;
            count++;
        }
        grandTotal += e.amount;
    }
    if (result != EOF || ferror(fp))
    {
        printf("Error reading expenses.\n");
        fclose(fp);
        return;
    }
    fclose(fp);
    printf("\n===== CATEGORY-WISE REPORT =====\n");
    printf("%-20s %15s\n", "Category", "Amount(Rs.)");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("%-20.20s %15.2f\n", categories[i].name, categories[i].total);
    }
    printf("------------------------------------\n");
    printf("%-20s %15.2f\n", "Total", grandTotal);
}
void monthlyReport(void)
{
    struct Expense e;
    int month, year;
    int expenseDay, expenseMonth, expenseYear;
    int count = 0;
    int result;
    double total = 0;
    printf("Enter month(1-12)");
    if (scanf("%d", &month) != 1 || month < 1 || month > 12)
    {
        printf("Invalid month.\n");
        clearInput();
        return;
    }
    clearInput();
    printf("Enter year: ");
    if (scanf("%d", &year) != 1 || year < 1 || year > 9999)
    {
        printf("Invalid year.\n");
        clearInput();
        return;
    }
    clearInput();
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open expenses file.\n");
        return;
    }
    printf("\n===== MONTHLY EXPENSE REPORT =====\n");
    printf("Month: %02d/%d\n\n", month, year);
    printf("%-5s %-12s %-15s %10s\n", "ID", "Date", "Category", "Amount");
    printf("---------------------------------------------\n");
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        if (sscanf(e.date, "%d/%d/%d", &expenseDay, &expenseMonth, &expenseYear) != 3)
        {
            continue;
        }
        if (expenseMonth == month &&
            expenseYear == year)
        {
            printf("%-5d %-12s %-15.15s %10.2f\n", e.id, e.date, e.category, e.amount);
            total += e.amount;
            count++;
        }
    }
    if (result != EOF || ferror(fp))
    {
        printf("Error reading expense records.\n");
        fclose(fp);
        return;
    }
    fclose(fp);
    printf("---------------------------------------------\n");
    if (count == 0)
    {
        printf("No expenses found for this month.\n");
    }
    else
    {
        printf("Number of expenses: %d\n", count);
        printf("Total expenses: Rs. %.2f\n", total);
        printf("Average expense: Rs. %.2f\n", total / count);
    }
}
void editExpense(void)
{
    struct Expense e;
    int editId;
    int found = 0;
    int result;
    int error = 0;
    printf("Enter expense ID to edit: ");
    if (scanf("%d", &editId) != 1)
    {
        printf("Invalid ID.\n");
        clearInput();
        return;
    }
    clearInput();
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open expenses file.\n");
        return;
    }
    FILE *temp = fopen("temp.csv", "w");
    if (temp == NULL)
    {
        printf("Unable to create temporary file.\n");
        fclose(fp);
        return;
    }
    while ((result = fscanf(fp, "%d,%10[^,],%29[^,],%99[^,],%f", &e.id, e.date, e.category, e.description, &e.amount)) == 5)
    {
        if (e.id == editId && found == 0)
        {
            found = 1;
            printf("\n===== CURRENT EXPENSE =====\n");
            printf("ID: %d\n", e.id);
            printf("Date: %s\n", e.date);
            printf("Category: %s\n", e.category);
            printf("Description: %s\n", e.description);
            printf("Amount: Rs. %.2f\n", e.amount);
            printf("\n===== ENTER NEW DETAILS =====\n");
            printf("Enter new date (DD/MM/YYYY): ");
            if (scanf(" %10[^\n]", e.date) != 1)
            {
                error = 1;
                break;
            }
            int next = getchar();
            if (next != '\n' || !validDate(e.date))
            {
                if (next != '\n' && next != EOF)
                {
                    clearInput();
                }
                printf("Invalid date.\n");
                error = 1;
                break;
            }
            printf("Enter new category: ");
            if (scanf(" %29[^\n]", e.category) != 1)
            {
                error = 1;
                break;
            }
            clearInput();
            printf("Enter new description: ");
            if (scanf(" %99[^\n]", e.description) != 1)
            {
                error = 1;
                break;
            }
            clearInput();
            printf("Enter new amount: ");
            if (scanf("%f", &e.amount) != 1 || e.amount <= 0 || !isfinite(e.amount))
            {
                clearInput();
                error = 1;
                break;
            }
            clearInput();
            if (strchr(e.date, ',') != NULL || strchr(e.category, ',') != NULL || strchr(e.description, ',') != NULL)
            {
                error = 1;
                break;
            }
        }
        if (fprintf(temp, "%d,%s,%s,%s,%.2f\n", e.id, e.date, e.category, e.description, e.amount) < 0)
        {
            error = 1;
            break;
        }
    }
    if (result != EOF || ferror(fp) || ferror(temp))
    {
        error = 1;
    }
    fclose(fp);
    if (fclose(temp) != 0)
    {
        error = 1;
    }
    if (error)
    {
        remove("temp.csv");
        printf("Editing failed. Original data preserved.\n");
        return;
    }
    if (found == 1)
    {
        if (rename("temp.csv", "expenses.csv") == 0)
        {
            printf("Expense updated successfully!\n");
        }
        else
        {
            perror("Unable to replace file");
        }
    }
    else
    {
        remove("temp.csv");
        printf("Expense not found.\n");
    }
}

int main()
{
    int choice;
    do
    {
        printf("================================\n");
        printf("====Personal Expense Tracker====\n");
        printf("================================\n");
        printf("1.Add Expense\n");
        printf("2.View Expenses\n");
        printf("3.Search Expenses\n");
        printf("4.Delete Expenses\n");
        printf("5.Total Expenses\n");
        printf("6.Category-wise report\n");
        printf("7.Monthly report\n");
        printf("8.Edit expense\n");
        printf("9.Exit\n");
        printf("Enter your option number(1-9): \n");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInput();
            choice = 0;
            continue;
        }
        clearInput();
        switch (choice)
        {
        case 1:
            addExpense();
            break;
        case 2:
            viewExpense();
            break;
        case 3:
            searchExpense();
            break;
        case 4:
            deleteExpense();
            break;
        case 5:
            totalExpenses();
            break;
        case 6:
            categoryreport();
            break;
        case 7:
            monthlyReport();
            break;
        case 8:
            editExpense();
            break;
        case 9:
            printf("Exiting program\n");
            break;
        default:
            printf("Invalid choice.\n");
            break;
        }
    } while (choice != 9);
    return 0;
}
