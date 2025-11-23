#include <stdio.h>
#include "functions.h"

int main() {

    char choiceStr[20];
    int choice = 0;

    while (choice != 5) {

        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Delete Product\n");
        printf("4. Generate Bill\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        scanf("%s", choiceStr);

        if (!isNumber(choiceStr)) {
            printf(" Invalid choice!\n");
            continue;
        }

        choice = stringToInt(choiceStr);

        switch (choice) {
            case 1: addProduct();       break;
            case 2: displayItems();     break;
            case 3: deleteItem();       break;
            case 4: generateBill();     break;
            case 5: printf("Goodbye!\n"); break;
            default: printf(" Invalid Option!\n");
        }
    }

    return 0;
}
