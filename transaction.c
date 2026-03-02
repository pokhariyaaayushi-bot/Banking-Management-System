#include <stdio.h>
#include "account.h"
#include "transaction.h"

int updateBalance(int id, float amount) {
    Account a;
    FILE *f = fopen("accounts.dat", "rb+");

    if (!f) {
        printf("File error!\n");
        return 0;
    }

    while (fread(&a, sizeof(Account), 1, f)) {
        if (a.id == id) {

            if (a.balance + amount < 0) {
                printf("Insufficient balance!\n");
                fclose(f);
                return 0;
            }

            a.balance += amount;
            fseek(f, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, f);
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    printf("Account not found!\n");
    return 0;
}

void deposit() {
    int id;
    float amt;

    printf("Enter ID for deposit: ");
    scanf("%d", &id);

    printf("Amount to deposit: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    if (updateBalance(id, amt))
        printf("Deposit successful.\n");
}

void withdraw() {
    int id;
    float amt;

    printf("Enter ID for withdrawal: ");
    scanf("%d", &id);

    printf("Amount to withdraw: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    if (updateBalance(id, -amt))
        printf("Withdrawal successful.\n");
}

void transfer() {
    int from, to;
    float amt;

    printf("Sender ID: ");
    scanf("%d", &from);

    printf("Receiver ID: ");
    scanf("%d", &to);

    printf("Amount to transfer: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    if (updateBalance(from, -amt)) {
        if (updateBalance(to, amt)) {
            printf("Transfer successful.\n");
        } else {
            updateBalance(from, amt);  // rollback
            printf("Transfer failed. Receiver not found.\n");
        }
    }
}