#include <stdio.h>
#include "menu.h"

int showMenu() {
    int choice;

    printf("\n===== Banking Management System =====\n");
    printf("1. Create Account\n");
    printf("2. Delete Account\n");
    printf("3. Display Accounts\n");
    printf("4. Deposit Money\n");
    printf("5. Withdraw Money\n");
    printf("6. Transfer Money\n");
    printf("7. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    return choice;
}