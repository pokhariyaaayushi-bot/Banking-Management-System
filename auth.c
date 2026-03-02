#include <stdio.h>
#include <string.h>
#include "auth.h"

int login() {
    char username[20], password[20];

    printf("===== Login =====\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0)
        return 1;

    return 0;
}