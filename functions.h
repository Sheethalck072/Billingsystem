#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_PRODUCTS 6
#define MAX_BILL_ITEMS 50

typedef enum {
    ITEM_WEIGHTED,   // items sold by weight (kg)
    ITEM_PACKED      // items sold as packs
} Category;

typedef struct {
    int id;
    char name[30];
    Category category;
    float basePrice;
} Product;

typedef struct {
    int custId;
    char name[50];
    char phone[20];
    float totalPurchase;
    int exists;
} Customer;

typedef struct {
    int id;
    char name[30];
    float unitValue;
    float qty;
    float weight;
    float unitPrice;
    float total;
} BillItem;

void clearBuffer();
int isDigitsOnly(char s[]);
int isFloatNumber(char s[]);
int convertStringToInt(char s[]);

void showProducts();
int addProduct();
void displayBill();
int deleteItem();
int generateBill();
void showAllBills();


#endif
