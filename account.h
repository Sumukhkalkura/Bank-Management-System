#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <time.h>

/* Transaction linked-list node */
typedef struct Transaction
{
    char type; /* 'D' = deposit, 'W' = withdrawal */
    double amount;
    time_t timestamp;
    struct Transaction *next;
} Transaction;

/* Account BST node */
typedef struct Account
{
    int accountNumber;
    char name[100];
    double balance;
    Transaction *transactionsHead;

    struct Account *left;
    struct Account *right;
} Account;

/* Create a new account node (dynamically allocated) */
Account *createAccount(int acctNo, const char *name, double initialBalance);

/* Insert an account into the BST and return the (possibly new) root */
Account *insertAccount(Account *root, int acctNo, const char *name, double initialBalance);

/* Search for an account by account number */
Account *searchAccount(Account *root, int acctNo);

/* Delete an account (and all its transactions) from the BST; return new root */
Account *deleteAccount(Account *root, int acctNo);

/* Update account name (you could add more update functions) */
int updateAccountName(Account *acc, const char *newName);

/* Add a transaction to an account; returns 0 on success, nonzero on error */
int addTransaction(Account *acc, char type, double amount);

/* Print the details of one account (including its transactions) */
void printAccount(const Account *acc);

/* Print all accounts (inorder traversal) */
void inorderPrint(const Account *root);

/* Free all memory of BST (accounts + all their transactions) */
void freeAllAccounts(Account *root);

/* Load accounts from a CSV file and return updated root */
Account *loadAccountsFromCSV(Account *root, const char *filename);

/* Save all accounts (inorder traversal) to a CSV file */
void saveAccountsToCSV(const Account *root, const char *filename);
int findMaxAccountNumber(const Account *root);

/* Append a single transaction to a CSV file */
void appendTransactionToCSV(int acctNo, char type, double amount, time_t timestamp);

void printAccountsTable(const Account *root);

#endif /* ACCOUNT_H */
