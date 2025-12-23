#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"

#define MAX_WEIGHT_STOCK 1000.0f   // kg
#define MAX_PACK_STOCK   1000      // packs


Customer currentCustomer;
BillItem bill[MAX_BILL_ITEMS];
int billCount = 0;

// PRODUCT LIST (renamed from MASTER)
Product PRODUCT_LIST[MAX_PRODUCTS] = {
    {101, "Rice",  ITEM_WEIGHTED, 50},
    {102, "Wheat", ITEM_WEIGHTED, 45},
    {103, "Sugar", ITEM_WEIGHTED, 40},
    {104, "Oil",   ITEM_PACKED,   0},
    {105, "Milk",  ITEM_PACKED,   0},
    {106, "Bread", ITEM_PACKED,   0}
};

// Pack prices
float milk025 = 12, milk05 = 20, milk1 = 38;
float oil05 = 60,  oil1 = 110;
float bread05 = 15, bread1 = 28;

// ----------------------------------------------------------
// CLEAR BUFFER
// ----------------------------------------------------------
void clearBuffer() {
    while (getchar() != '\n');
}

// ----------------------------------------------------------
// VALIDATE INTEGER STRING (digits only)
// ----------------------------------------------------------
int isDigitsOnly(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] < '0' || s[i] > '9') return 0;
    return 1;
}

// ----------------------------------------------------------
// VALIDATE FLOAT STRING (digits + one dot)
// ----------------------------------------------------------
int isFloatNumber(char s[]) {
    int dot = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '.') {
            dot++;
            if (dot > 1) return 0;
        } else if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

// ----------------------------------------------------------
//  Simple string → integer conversion
// ----------------------------------------------------------
int convertStringToInt(char s[]) {
    int number = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        number = number * 10 + (s[i] - '0');  // build number
    }
    return number;
}

// ----------------------------------------------------------
// LOAD CUSTOMER
// ----------------------------------------------------------
int loadCustomer() {
    char temp[20];

    printf("Enter Customer ID: ");
    scanf("%19s", temp);
    clearBuffer();

    if (!isDigitsOnly(temp)) {
        printf("Invalid Customer ID!\n");
        return 0;
    }

    currentCustomer.custId = convertStringToInt(temp);
    currentCustomer.exists = 0;
    currentCustomer.totalPurchase = 0;

    FILE *fp = fopen("customers.txt", "r");
    if (fp) {
        int id;
        char name[50], phone[20];
        float total;

        while (fscanf(fp, "%d %49s %19s %f",
                      &id, name, phone, &total) == 4) {

            if (id == currentCustomer.custId) {
                strcpy(currentCustomer.name, name);
                strcpy(currentCustomer.phone, phone);
                currentCustomer.totalPurchase = total;
                currentCustomer.exists = 1;
            }
        }
        fclose(fp);
    }

    // --- PHONE VALIDATION ---
    while (1) {
        printf("Enter Phone (10 digits): ");
        scanf("%19s", currentCustomer.phone);
        clearBuffer();

        if (!isDigitsOnly(currentCustomer.phone)) {
            printf("Invalid! Phone must contain only digits.\n");
            continue;
        }

        int len = strlen(currentCustomer.phone);
        if (len != 10) {
            printf("Invalid! Phone number must be exactly 10 digits.\n");
            continue;
        }

        break;  // valid phone
    }

    currentCustomer.totalPurchase = 0;
}

// ----------------------------------------------------------
// SAVE CUSTOMER TOTAL
// ----------------------------------------------------------
void saveCustomerTotal(float newTotal) {
    currentCustomer.totalPurchase = newTotal;

    FILE *old = fopen("customers.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    int id;
    char name[50], phone[20];
    float total;
    int found = 0;

    if (old) {
        while (fscanf(old, "%d %49s %19s %f",
                      &id, name, phone, &total) == 4) {

            if (id == currentCustomer.custId) {
                fprintf(temp, "%d %s %s %.2f\n",
                        id, currentCustomer.name,
                        currentCustomer.phone,
                        currentCustomer.totalPurchase);
                found = 1;
            } else {
                fprintf(temp, "%d %s %s %.2f\n", id, name, phone, total);
            }
        }
        fclose(old);
    }

    if (!found) {
        fprintf(temp, "%d %s %s %.2f\n",
                currentCustomer.custId,
                currentCustomer.name,
                currentCustomer.phone,
                currentCustomer.totalPurchase);
    }

    fclose(temp);

    remove("customers.txt");
    rename("temp.txt", "customers.txt");
}

// ----------------------------------------------------------
// SHOW PRODUCTS
// ----------------------------------------------------------
void showProducts() {
    printf("\nID   Name         Prices\n");
    printf("----------------------------------\n");

    printf("101  Rice       Rs 50.00/kg\n");
    printf("102  Wheat      Rs 45.00/kg\n");
    printf("103  Sugar      Rs 40.00/kg\n");
    printf("104  Oil        0.5L=Rs60 | 1L=Rs110\n");
    printf("105  Milk       0.25L=Rs12 | 0.5L=Rs20 | 1L=Rs38\n");
    printf("106  Bread      0.5lb=Rs15 | 1lb=Rs28\n");
}

// ----------------------------------------------------------
// ADD PRODUCT
// ----------------------------------------------------------
int addProduct() {
    char temp[20];

    while (1) {
        showProducts();

        /* -------- PRODUCT ID -------- */
        int attempts = 0, id = -1;

        while (attempts < 3) {
            printf("\nEnter Product ID: ");
            scanf("%19s", temp);
            clearBuffer();

            if (isDigitsOnly(temp)) {
                int tempId = convertStringToInt(temp);
                for (int i = 0; i < MAX_PRODUCTS; i++) {
                    if (PRODUCT_LIST[i].id == tempId) {
                        id = tempId;
                        break;
                    }
                }
                if (id != -1) break;
            }

            printf("Invalid Product ID!\n");
            attempts++;
        }

        if (attempts == 3) {
            printf("Too many invalid attempts! Try again.\n");
            continue;
        }

        Product p;
        for (int i = 0; i < MAX_PRODUCTS; i++)
            if (PRODUCT_LIST[i].id == id)
                p = PRODUCT_LIST[i];

        /* -------- WEIGHTED ITEMS -------- */
        if (p.category == ITEM_WEIGHTED) {
            char w[20];
            float kg = 0;
            int watt = 0;

            while (watt < 3) {
                printf("Enter weight in KG: ");
                scanf("%19s", w);
                clearBuffer();

                if (isFloatNumber(w)) {
                    kg = atof(w);
                    if (kg > 0 && kg <= MAX_WEIGHT_STOCK) break;
                    if (kg > MAX_WEIGHT_STOCK)
                        printf("Stock is limited! Max available: %.0f kg\n", MAX_WEIGHT_STOCK);
                } else {
                    printf("Invalid weight!\n");
                }
                watt++;
            }

            if (watt == 3) {
                printf("Too many invalid attempts! Try again.\n");
                continue;
            }

            bill[billCount] = (BillItem){id, "", 1, kg, kg, p.basePrice, kg * p.basePrice};
            strcpy(bill[billCount].name, p.name);
        }

        /* -------- PACKED ITEMS -------- */
        else {
            char s[20], pk[20];
            float size = 0, price = 0;
            int packs = 0, satt = 0, patt = 0;

            /* Pack size */
            while (satt < 3) {
                printf("Enter pack size: ");
                scanf("%19s", s);
                clearBuffer();

                if (isFloatNumber(s)) {
                    size = atof(s);
                    if (size > 0) break;
                }
                printf("Invalid pack size!\n");
                satt++;
            }

            if (satt == 3) {
                printf("Too many invalid attempts! Try again.\n");
                continue;
            }

            /* Price */
            if (id == 105) {
                if (size == 0.25) price = milk025;
                else if (size == 0.5) price = milk05;
                else if (size == 1) price = milk1;
                else { printf("Invalid milk size!\n"); continue; }
            } else if (id == 104) {
                if (size == 0.5) price = oil05;
                else if (size == 1) price = oil1;
                else { printf("Invalid oil size!\n"); continue; }
            } else if (id == 106) {
                if (size == 0.5) price = bread05;
                else if (size == 1) price = bread1;
                else { printf("Invalid bread size!\n"); continue; }
            }

            /* Pack count */
            while (patt < 3) {
                printf("Enter number of packs: ");
                scanf("%19s", pk);
                clearBuffer();

                if (isDigitsOnly(pk)) {
                    packs = convertStringToInt(pk);
                    if (packs > 0 && packs <= MAX_PACK_STOCK) break;
                    if (packs > MAX_PACK_STOCK)
                        printf("Stock is limited! Max available: %d packs\n", MAX_PACK_STOCK);
                } else {
                    printf("Invalid pack count!\n");
                }
                patt++;
            }

            if (patt == 3) {
                printf("Too many invalid attempts! Try again.\n");
                continue;
            }

            bill[billCount] = (BillItem){id, "", size, packs, size * packs, price, packs * price};
            strcpy(bill[billCount].name, p.name);
        }

        billCount++;
        printf("Product Added!\n");
        return 1;
    }
}


// ----------------------------------------------------------
// DISPLAY BILL
// ----------------------------------------------------------
void displayBill() {
    if (billCount == 0) {
        printf("Cart is empty.\n");
        return;
    }

    printf("\nID   Name     Unit   Qty   Weight   Price    Total\n");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < billCount; i++) {
        printf("%d   %-8s %-5.2f %-5.2f %-7.2f %.2f   %.2f\n",
               bill[i].id,
               bill[i].name,
               bill[i].unitValue,
               bill[i].qty,
               bill[i].weight,
               bill[i].unitPrice,
               bill[i].total);
    }
}

// ----------------------------------------------------------
// DELETE ITEM
// ----------------------------------------------------------
int deleteItem() {
    char temp[20];

    printf("Enter Product ID to delete: ");
    scanf("%19s", temp);
    clearBuffer();

    if (!isDigitsOnly(temp)) {
        printf("Invalid ID.\n");
        return 0;
    }

    int id = convertStringToInt(temp);

    for (int i = 0; i < billCount; i++) {
        if (bill[i].id == id) {
            for (int j = i; j < billCount - 1; j++)
                bill[j] = bill[j + 1];

            billCount--;
            printf("Item deleted.\n");
            return 1;
        }
    }

    printf("ID not found.\n");
    return 0;
}

// ----------------------------------------------------------
// GENERATE FINAL BILL
// ----------------------------------------------------------
int generateBill() {
    if (billCount == 0) {
        printf("Nothing in cart.\n");
        return 0;
    }

    // -----------------------
    // GET CUSTOMER NAME
    // -----------------------
    printf("Enter Customer Name: ");
    fgets(currentCustomer.name, sizeof(currentCustomer.name), stdin);
    currentCustomer.name[strcspn(currentCustomer.name, "\n")] = 0;

    // -----------------------
    // GET PHONE WITH VALIDATION
    // -----------------------
    char ph[20];
    while (1) {
        printf("Enter Phone Number (10 digits): ");
        scanf("%19s", ph);
        clearBuffer();

        if (!isDigitsOnly(ph)) {
            printf("Invalid! Phone must contain only digits.\n");
            continue;
        }
        if (strlen(ph) != 10) {
            printf("Invalid! Phone must be exactly 10 digits.\n");
            continue;
        }
        strcpy(currentCustomer.phone, ph);
        break;
    }

    // -----------------------
    // CALCULATE TOTAL
    // -----------------------
    float subtotal = 0;

    printf("\n======= FINAL BILL =======\n");
    printf("Customer: %s\n", currentCustomer.name);
    printf("Phone: %s\n\n", currentCustomer.phone);

    printf("ID   Name        Qty       Price      Total\n");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < billCount; i++) {
        printf("%d   %-10s %-6.2f   %-6.2f   %-6.2f\n",
               bill[i].id,
               bill[i].name,
               bill[i].qty,
               bill[i].unitPrice,
               bill[i].total);

        subtotal += bill[i].total;
    }

    float gst = subtotal * 0.02;
    float grandTotal = subtotal + gst;

    printf("\nSubtotal     : %.2f\n", subtotal);
    printf("GST (2%%)     : %.2f\n", gst);
    printf("Grand Total  : %.2f\n", grandTotal);

    // -----------------------
    // SAVE TO bill.txt
    // -----------------------
    FILE *fp = fopen("bill.txt", "a");

    fprintf(fp, "\n======= BILL RECORD =======\n");
    fprintf(fp, "Customer: %s\n", currentCustomer.name);
    fprintf(fp, "Phone: %s\n\n", currentCustomer.phone);

    fprintf(fp, "ID   Name        Qty       Price      Total\n");
    fprintf(fp, "----------------------------------------------\n");

    for (int i = 0; i < billCount; i++) {
        fprintf(fp, "%d   %-10s %-6.2f   %-6.2f   %-6.2f\n",
                bill[i].id,
                bill[i].name,
                bill[i].qty,
                bill[i].unitPrice,
                bill[i].total);
    }

    fprintf(fp, "\nSubtotal     : %.2f\n", subtotal);
    fprintf(fp, "GST (2%%)     : %.2f\n", gst);
    fprintf(fp, "Grand Total  : %.2f\n", grandTotal);
    fprintf(fp, "===============================\n\n");

    fclose(fp);

    // -----------------------
    // UPDATE CUSTOMER FILE
    // -----------------------
    FILE *cf = fopen("customers.txt", "a");
    fprintf(cf, "%s %s %.2f\n", currentCustomer.name, currentCustomer.phone, grandTotal);
    fclose(cf);

    // RESET CART
    billCount = 0;

    printf("\nBill successfully generated and saved!\n");
    return 1;
}
void showAllBills() {
    clearBuffer();   // flush leftover newline

    FILE *fp = fopen("bill.txt", "r");

    if (!fp) {
        printf("No bills found!\n");
        return;
    }

    char line[300];

    printf("\n=========== ALL SAVED BILLS ===========\n\n");

    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    printf("\n========================================\n");

    fclose(fp);
}




