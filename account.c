#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "account.h"

extern Account *root;

/* ---------------------------------------------------------
   Find maximum account number in BST
   --------------------------------------------------------- */
int findMaxAccountNumber(const Account *root)
{
    if (!root)
        return 0;
    while (root->right)
        root = root->right;
    return root->accountNumber;
}

/* ---------------------------------------------------------
   Create a new account node
   --------------------------------------------------------- */
Account *createAccount(int acctNo, const char *name, double initialBalance)
{
    Account *acc = malloc(sizeof(Account));
    if (!acc)
        return NULL;

    acc->accountNumber = acctNo;
    strncpy(acc->name, name, sizeof(acc->name) - 1);
    acc->name[sizeof(acc->name) - 1] = '\0';
    acc->balance = initialBalance;

    acc->transactionsHead = NULL;
    acc->left = acc->right = NULL;

    return acc;
}

/* ---------------------------------------------------------
   Insert into BST
   --------------------------------------------------------- */
Account *insertAccount(Account *root, int acctNo, const char *name, double initialBalance)
{
    if (!root)
        return createAccount(acctNo, name, initialBalance);

    if (acctNo < root->accountNumber)
        root->left = insertAccount(root->left, acctNo, name, initialBalance);
    else if (acctNo > root->accountNumber)
        root->right = insertAccount(root->right, acctNo, name, initialBalance);
    else
        fprintf(stderr, "Error: Account %d already exists.\n", acctNo);

    saveAccountsToCSV(root, "accounts.csv");
    return root;
}

/* ---------------------------------------------------------
   Search for account
   --------------------------------------------------------- */
Account *searchAccount(Account *root, int acctNo)
{
    if (!root)
        return NULL;
    if (acctNo == root->accountNumber)
        return root;
    if (acctNo < root->accountNumber)
        return searchAccount(root->left, acctNo);
    return searchAccount(root->right, acctNo);
}

/* ---------------------------------------------------------
   Helper: find min node
   --------------------------------------------------------- */
static Account *findMinAccount(Account *root)
{
    while (root && root->left)
        root = root->left;
    return root;
}

/* ---------------------------------------------------------
   Free transaction list
   --------------------------------------------------------- */
static void freeTransactionList(Transaction *head)
{
    Transaction *cur = head;
    while (cur)
    {
        Transaction *next = cur->next;
        free(cur);
        cur = next;
    }
}

/* ---------------------------------------------------------
   Delete account from BST
   --------------------------------------------------------- */
Account *deleteAccount(Account *root, int acctNo)
{
    if (!root)
    {
        printf("Account %d not found.\n", acctNo);
        return NULL;
    }

    if (acctNo < root->accountNumber)
        root->left = deleteAccount(root->left, acctNo);

    else if (acctNo > root->accountNumber)
        root->right = deleteAccount(root->right, acctNo);

    else
    {
        if (!root->left)
        {
            Account *temp = root->right;
            freeTransactionList(root->transactionsHead);
            free(root);
            return temp;
        }
        else if (!root->right)
        {
            Account *temp = root->left;
            freeTransactionList(root->transactionsHead);
            free(root);
            return temp;
        }

        Account *succ = findMinAccount(root->right);

        root->accountNumber = succ->accountNumber;
        strncpy(root->name, succ->name, sizeof(root->name) - 1);
        root->balance = succ->balance;

        freeTransactionList(root->transactionsHead);
        root->transactionsHead = NULL;

        root->right = deleteAccount(root->right, succ->accountNumber);
    }

    saveAccountsToCSV(root, "accounts.csv");
    return root;
}

/* ---------------------------------------------------------
   Update account name
   --------------------------------------------------------- */
int updateAccountName(Account *acc, const char *newName)
{
    if (!acc || !newName)
        return -1;

    strncpy(acc->name, newName, sizeof(acc->name) - 1);
    acc->name[sizeof(acc->name) - 1] = '\0';

    saveAccountsToCSV(root, "accounts.csv");
    return 0;
}

/* ---------------------------------------------------------
   Add transaction
   --------------------------------------------------------- */
int addTransaction(Account *acc, char type, double amount)
{
    if (!acc)
        return -1;
    if (type != 'D' && type != 'W')
        return -2;
    if (amount < 0)
        return -3;

    Transaction *t = malloc(sizeof(Transaction));
    if (!t)
        return -4;

    t->type = type;
    t->amount = amount;
    t->timestamp = time(NULL);
    t->next = acc->transactionsHead;
    acc->transactionsHead = t;

    if (type == 'D')
        acc->balance += amount;
    else
    {
        if (acc->balance < amount)
        {
            printf("Insufficient balance.\n");
            acc->transactionsHead = t->next;
            free(t);
            return -5;
        }
        acc->balance -= amount;
    }

    appendTransactionToCSV(acc->accountNumber, type, amount, t->timestamp);
    saveAccountsToCSV(root, "accounts.csv");
    return 0;
}

/* ---------------------------------------------------------
   Print single account (used only in Search)
   --------------------------------------------------------- */
void printAccount(const Account *acc)
{
    if (!acc)
        return;

    printf("\n========================================\n");
    printf("           ACCOUNT DETAILS\n");
    printf("========================================\n");
    printf("Account Number : %d\n", acc->accountNumber);
    printf("Name           : %s\n", acc->name);
    printf("Balance        : %.2lf\n", acc->balance);
    printf("----------------------------------------\n");
    printf("Transactions:\n");

    Transaction *t = acc->transactionsHead;

    if (!t)
        printf("  No transactions.\n");
    else
    {
        while (t)
        {
            struct tm *tm_info = localtime(&t->timestamp);
            char buf[32];
            strftime(buf, 32, "%Y-%m-%d %H:%M:%S", tm_info);

            printf("  [%s] %-9s Amount: %.2lf\n",
                   buf,
                   (t->type == 'D' ? "Deposit" : "Withdraw"),
                   t->amount);
            t = t->next;
        }
    }
    printf("========================================\n");
}

/* ---------------------------------------------------------
   Print ALL accounts in table format
   --------------------------------------------------------- */
void printAccountsTable(const Account *root)
{
    printf("\n========================================\n");
    printf("           ALL ACCOUNT DETAILS\n");
    printf("========================================\n");
    printf("%-10s | %-20s | %-10s\n",
           "AcctNo", "Name", "Balance");
    printf("--------------------------------------------------------------\n");

    // INLINE HELPER FUNCTION
    void inorder(const Account *node){
        if (!node)
            return;

        inorder(node->left);

        printf("%-10d | %-20s | %-10.2lf\n",
               node->accountNumber,
               node->name,
               node->balance);

        inorder(node->right);
    }

    inorder(root);

    printf("--------------------------------------------------------------\n");
}

/* ---------------------------------------------------------
   Load accounts from CSV
   --------------------------------------------------------- */
Account *loadAccountsFromCSV(Account *root, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        perror("Error opening CSV");
        return root;
    }

    char line[256];

    while (fgets(line, sizeof(line), fp))
    {
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        int acctNo;
        char name[100];
        double balance;

        if (sscanf(line, "%d,%99[^,],%lf", &acctNo, name, &balance) == 3)
        {
            root = insertAccount(root, acctNo, name, balance);
        }
    }

    fclose(fp);
    printf("Accounts loaded.\n");

    saveAccountsToCSV(root, "accounts.csv");
    return root;
}

/* ---------------------------------------------------------
   Append one transaction record to CSV
   --------------------------------------------------------- */
void appendTransactionToCSV(int acctNo, char type, double amount, time_t timestamp)
{
    FILE *fp = fopen("transactions.csv", "a");
    if (!fp)
    {
        perror("transactions.csv");
        return;
    }

    fprintf(fp, "%d,%c,%.2lf,%ld\n", acctNo, type, amount, timestamp);
    fclose(fp);
}

/* ---------------------------------------------------------
   Save accounts to CSV
   --------------------------------------------------------- */
static void saveAccountsInorder(const Account *root, FILE *fp)
{
    if (!root)
        return;
    saveAccountsInorder(root->left, fp);
    fprintf(fp, "%d,%s,%.2lf\n", root->accountNumber, root->name, root->balance);
    saveAccountsInorder(root->right, fp);
}

void saveAccountsToCSV(const Account *root, const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        perror("Error opening accounts.csv");
        return;
    }

    saveAccountsInorder(root, fp);
    fclose(fp);
}

/* ---------------------------------------------------------
   Free all memory
   --------------------------------------------------------- */
void freeAllAccounts(Account *root)
{
    if (!root)
        return;

    freeAllAccounts(root->left);
    freeAllAccounts(root->right);
    freeTransactionList(root->transactionsHead);
    free(root);
}
