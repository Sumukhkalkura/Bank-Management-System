#include <stdio.h>
#include <stdlib.h>
#include "account.h"

Account *root = NULL;         // Global BST root
int nextAccountNumber = 1000; // Will be updated after loading CSV

void showMenu(void)
{
    printf("\n=== Bank Account Management ===\n");
    printf("1. Insert new account\n");
    printf("2. Delete account\n");
    printf("3. Search account\n");
    printf("4. Update account name\n");
    printf("5. Add transaction\n");
    printf("6. Print all accounts\n");
    printf("7. Generate report\n");
    printf("8. Exit\n");

    printf("Enter your choice: ");
}

int main(void)
{
    // Load from master file and copy to working file
    root = loadAccountsFromCSV(root, "bankdetails.csv");
    saveAccountsToCSV(root, "accounts.csv");
    printf("Loaded data from bankdetails.csv into accounts.csv\n");

    // AUTO-DETECT NEXT ACCOUNT NUMBER
    int maxAcct = findMaxAccountNumber(root);
    nextAccountNumber = (maxAcct > 0) ? maxAcct + 1 : 1001;

    int choice = 0;

    while (1)
    {
        showMenu();
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number between 1 and 8.\n");
            while (getchar() != '\n')
                ; // clear invalid input
            continue;
        }

        if (choice == 1)
        {
            int acctNo = nextAccountNumber++; // AUTO-GENERATED
            char name[100];
            double initialBalance;

            printf("Auto-generated Account Number: %d\n", acctNo);

            printf("Enter name: ");
            scanf(" %99[^\n]", name);

            printf("Enter initial balance: ");
            scanf("%lf", &initialBalance);

            root = insertAccount(root, acctNo, name, initialBalance);
        }
        else if (choice == 2)
        {
            int acctNo;
            printf("Enter account number to delete: ");
            scanf("%d", &acctNo);
            root = deleteAccount(root, acctNo);
        }
        else if (choice == 3)
        {
            int acctNo;
            printf("Enter account number to search: ");
            scanf("%d", &acctNo);
            Account *acc = searchAccount(root, acctNo);
            if (acc)
                printAccount(acc);
            else
                printf("Account number %d not found.\n", acctNo);
        }
        else if (choice == 4)
        {
            int acctNo;
            char newName[100];
            printf("Enter account number to update: ");
            scanf("%d", &acctNo);
            Account *acc = searchAccount(root, acctNo);
            if (acc)
            {
                printf("Enter new name: ");
                scanf(" %99[^\n]", newName);
                if (updateAccountName(acc, newName) == 0)
                    printf("Name updated successfully.\n");
                else
                    printf("Name update failed.\n");
            }
            else
            {
                printf("Account number %d not found.\n", acctNo);
            }
        }
        else if (choice == 5)
        {
            int acctNo;
            char type;
            double amount;
            printf("Enter account number: ");
            scanf("%d", &acctNo);

            Account *acc = searchAccount(root, acctNo);
            if (acc)
            {
                printf("Enter transaction type (D/W): ");
                scanf(" %c", &type);
                printf("Enter amount: ");
                scanf("%lf", &amount);

                int rc = addTransaction(acc, type, amount);
                if (rc == 0)
                    printf("Transaction added successfully.\n");
                else
                    printf("Transaction failed (error %d).\n", rc);
            }
            else
            {
                printf("Account number %d not found.\n", acctNo);
            }
        }
        else if (choice == 6)
        {
            printf("\n--- List of all accounts ---\n");
            printAccountsTable(root);
        }
        else if (choice == 7)
        {
            FILE *fp = fopen("transactions.csv", "r");
            if (!fp)
            {
                printf("No transactions found or transactions.csv could not be opened.\n");
            }
            else
            {
                char acct[50], type[10], amt[50], stamp[50];

                printf("\n========================================\n");
                printf("         TRANSACTION REPORT\n");
                printf("========================================\n");
                printf("%-12s | %-10s | %-10s | %-20s\n",
                       "AccountNo", "Type", "Amount", "Timestamp");
                printf("-------------------------------------------------------------\n");

                char line[256];
                while (fgets(line, sizeof(line), fp))
                {
                    // CSV format: acctNo,Type,Amount,Timestamp
                    sscanf(line, "%[^,],%[^,],%[^,],%s", acct, type, amt, stamp);

                    printf("%-12s | %-10s | %-10s | %-20s\n",
                           acct, type, amt, stamp);
                }

                printf("-------------------------------------------------------------\n");
                fclose(fp);
            }
        }

        else if (choice == 8)
        {
            break;
        }
        else
        {
            printf("Invalid choice. Try again.\n");
        }
    }

    /* Before freeing memory, save all data and sync master file */
    saveAccountsToCSV(root, "accounts.csv");

    // Overwrite bankdetails.csv with accounts.csv
    FILE *src = fopen("accounts.csv", "r");
    FILE *dest = fopen("bankdetails.csv", "w");
    if (src && dest)
    {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), src))
        {
            fputs(buffer, dest);
        }
        fclose(src);
        fclose(dest);
        printf("bankdetails.csv updated successfully.\n");
    }
    else
    {
        perror("Error syncing bankdetails.csv");
        if (src)
            fclose(src);
        if (dest)
            fclose(dest);
    }

    freeAllAccounts(root);
    printf("Exiting. Memory freed.\n");
    return 0;
}
