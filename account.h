#ifndef ACCOUNT_H
#define ACCOUNT_H

/* shared account structure used across modules */
typedef struct {
    int id;
    char name[50];
    float balance;
} Account;

/* account management operations */
void createAccount();
void deleteAccount();
void displayAccounts();

#endif