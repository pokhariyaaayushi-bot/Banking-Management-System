#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account.h"

void createAccount() {
    Account a, temp;
    FILE *f = fopen("accounts.dat", "ab+");

    if (!f) {
        printf("File error!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%d", &a.id);

    rewind(f);
    while (fread(&temp, sizeof(Account), 1, f)) {
        if (temp.id == a.id) {
            printf("Account with this ID already exists!\n");
            fclose(f);
            return;
        }
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if (a.balance < 0) {
        printf("Invalid balance!\n");
        fclose(f);
        return;
    }

    fwrite(&a, sizeof(Account), 1, f);
    fclose(f);

    printf("Account created successfully.\n");
}

void deleteAccount() {
    int id, found = 0;
    Account a;
    FILE *f = fopen("accounts.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (!f || !temp) {
        printf("File error!\n");
        return;
    }

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fread(&a, sizeof(Account), 1, f)) {
        if (a.id != id) {
            fwrite(&a, sizeof(Account), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(f);
    fclose(temp);

    remove("accounts.dat");
    rename("temp.dat", "accounts.dat");

    if (found)
        printf("Account deleted successfully.\n");
    else
        printf("Account not found.\n");
}

void displayAccounts() {
    Account a;
    FILE *f = fopen("accounts.dat", "rb");

    if (!f) {
        printf("No accounts to display.\n");
        return;
    }

    printf("\n--- Account List ---\n");
    while (fread(&a, sizeof(Account), 1, f)) {
        printf("ID: %d | Name: %s | Balance: %.2f\n",
               a.id, a.name, a.balance);
    }

    fclose(f);
}
