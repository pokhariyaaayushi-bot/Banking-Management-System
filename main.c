#include <stdio.h>
#include "auth.h"
#include "account.h"
#include "transaction.h"
#include "menu.h"

int main() {

    if (!login()) {
        printf("Authentication failed. Exiting...\n");
        return 1;
    }

    int choice;

    do {
        choice = showMenu();

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deleteAccount(); break;
            case 3: displayAccounts(); break;
            case 4: deposit(); break;
            case 5: withdraw(); break;
            case 6: transfer(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }

    } while (choice != 7);

    return 0;
}