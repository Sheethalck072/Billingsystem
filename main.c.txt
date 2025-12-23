#include <stdio.h>
#include "functions.h"
#include "functions.c"

int main() {
    int choice;
    char temp[20];

    while (1) {

        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display Cart\n");
        printf("3. Delete Item\n");
        printf("4. Generate Final Bill\n");
        printf("5. Exit\n");
        printf("6. Show All Bills\n");

        int attempts = 0;

        while (attempts < 3) {
            printf("Enter choice: ");
            scanf("%19s", temp);
            clearBuffer();

            if (isDigitsOnly(temp)) {
                choice = convertStringToInt(temp);

                if (choice >= 1 && choice <= 6) {
                    break;   // valid
                } else {
                    printf("Invalid choice!\n");
                }
            } else {
                printf("Invalid input! Enter numbers only.\n");
            }

            attempts++;
        }

        if (attempts == 3) {
            printf("\nToo many invalid attempts! Exiting program...\n");
            continue;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayBill(); break;
            case 3: deleteItem(); break;
            case 4: generateBill(); break;
            case 5:
                printf("Thank you for shopping!\n");
                return 0;
            case 6: showAllBills(); break;
            default:
                printf("Invalid choice.\n");
        }
    }
}
