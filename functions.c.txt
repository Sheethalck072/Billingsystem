#include <stdio.h>
#include <string.h>
#include <time.h>
#include "functions.h"

// ============= GLOBAL VARIABLES =============
float GST = 0.05;

struct Product master[6] = {
    {101, "Rice", 50},
    {102, "Wheat", 45},
    {103, "Sugar", 40},
    {104, "Oil", 120},
    {105, "Milk", 30},
    {106, "Bread", 25}
};

struct BillItem bill[50];
int count = 0;

// ============= UTILITY FUNCTIONS =============
int isNumber(char *p) {
    while (*p) {
        if (*p < '0' || *p > '9') return 0;
        p++;
    }
    return 1;
}

int stringToInt(char *p) {
    int n = 0;
    while (*p) {
        n = n * 10 + (*p - '0');
        p++;
    }
    return n;
}

// ============= CORE FEATURES =============
void showProducts() {
    printf("\nAvailable Products:\n");
    for (int i = 0; i < 6; i++)
        printf("%d - %-10s (Rs %.2f)\n",
               master[i].id, master[i].name, master[i].pricePerUnit);
}

void addProduct() {
    char input[20];
    float weight;
    int id;

    showProducts();

    printf("\nEnter Product ID: ");
    scanf("%s", input);

    if (!isNumber(input)) {
        printf(" Invalid ID!\n");
        return;
    }

    id = stringToInt(input);
    int found = -1;

    for (int i = 0; i < 6; i++)
        if (master[i].id == id)
            found = i;

    if (found == -1) {
        printf(" Product not found!\n");
        return;
    }

    if (id == 101 || id == 102 || id == 103) {
        printf("Enter weight in KG: ");
        scanf("%f", &weight);
    } else {
        float packSize;
        int packs;
        printf("Enter pack size (0.5 or 1): ");
        scanf("%f", &packSize);
        printf("Enter number of packs: ");
        scanf("%d", &packs);

        weight = packSize * packs;
    }

    if (weight <= 0) {
        printf(" Invalid quantity!\n");
        return;
    }

    bill[count].id = id;
    strcpy(bill[count].name, master[found].name);
    bill[count].weight = weight;
    bill[count].price = master[found].pricePerUnit;
    bill[count].total = weight * master[found].pricePerUnit;

    count++;
    printf(" Product Added!\n");
}

void displayItems() {
    if (count == 0) {
        printf("No items added.\n");
        return;
    }

    printf("\n%-5s %-10s %-10s %-10s %-10s\n",
           "ID", "Name", "Price", "Qty", "Total");

    for (int i = 0; i < count; i++)
        printf("%-5d %-10s %-10.2f %-10.2f %-10.2f\n",
               bill[i].id, bill[i].name,
               bill[i].price, bill[i].weight, bill[i].total);
}

void deleteItem() {
    if (count == 0) {
        printf("No items to delete!\n");
        return;
    }

    int id;
    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (bill[i].id == id) {
            for (int j = i; j < count - 1; j++)
                bill[j] = bill[j + 1];
            count--;
            printf("Item Deleted!\n");
            return;
        }
    }

    printf("Item not found!\n");
}

void saveBillToFile(float subtotal, float tax, float finalAmount) {
    FILE *fp = fopen("bill.txt", "a");

    if (!fp) {
        printf("❌ Cannot open bill.txt\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    fprintf(fp, "\n===== BILL (%04d-%02d-%02d) =====\n",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);

    for (int i = 0; i < count; i++)
        fprintf(fp, "%d %s %.2f %.2f %.2f\n",
                bill[i].id, bill[i].name,
                bill[i].price, bill[i].weight, bill[i].total);

    fprintf(fp, "Subtotal: %.2f\nGST: %.2f\nTotal: %.2f\n",
            subtotal, tax, finalAmount);

    fclose(fp);
    printf(" Bill saved to bill.txt\n");
}

void generateBill() {
    if (count == 0) {
        printf("No items to bill!\n");
        return;
    }

    float subtotal = 0;
    for (int i = 0; i < count; i++)
        subtotal += bill[i].total;

    float tax = subtotal * GST;
    float finalAmount = subtotal + tax;

    printf("\n========== FINAL BILL ==========\n");
    displayItems();
    printf("\nSubtotal : %.2f\n", subtotal);
    printf("GST (5%%): %.2f\n", tax);
    printf("Total    : %.2f\n", finalAmount);
    printf("================================\n");

    saveBillToFile(subtotal, tax, finalAmount);

    count = 0;
}

