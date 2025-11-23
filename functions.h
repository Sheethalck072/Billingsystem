#ifndef FUNCTIONS_H
#define FUNCTIONS_H

// ============= STRUCTURES =============
struct Product {
    int id;
    char name[20];
    float pricePerUnit;
};

struct BillItem {
    int id;
    char name[20];
    float weight;
    float price;
    float total;
};

// ============= EXTERNAL VARIABLES =============
extern struct Product master[6];
extern struct BillItem bill[50];
extern int count;
extern float GST;

// ============= FUNCTION DECLARATIONS =============
int isNumber(char *p);
int stringToInt(char *p);

// Core
void showProducts();
void addProduct();
void displayItems();
void deleteItem();
void generateBill();

// File Handling
void saveBillToFile(float subtotal, float tax, float finalAmount);

#endif
