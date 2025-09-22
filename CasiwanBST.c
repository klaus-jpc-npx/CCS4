/* 
 John Paul Casiwan
 Date started: September 19, 2025(Friday)
 Date finished: September 22, 2025(Monday)

 This program replicates a very simple inventory system. As instructed, it utilizes 3 binary 
 search trees to manage items, sales and goods as well as display functions for all three and 
 an edit function for the item. I used a temporary function to fill at least 10 items so I 
 could see if the display functions worked, uncomment line 87 in main() to use it.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <stdbool.h>

#define TAG 4
#define NAME 31

typedef struct {
    char itemID[TAG];
    char itemName[NAME];
    int quantity;
    float itemPrice;
} ITEMREC;

typedef struct itemNd* itemPtr;
struct itemNd {
    ITEMREC item;
    itemPtr left;
    itemPtr right;
} ITEM;

typedef struct {
    char itemID[TAG];
    int transNo;
    int quantitySold;
} SALESREC;

typedef struct salesNd* salesPtr;
struct salesNd {
    SALESREC sale;
    salesPtr left;
    salesPtr right;
} SALES;

typedef struct {
    char itemID[TAG];
    int transNo;
    int quantityReceived;
} GOODSREC;

typedef struct goodsNd* goodsPtr;
struct goodsNd {
    GOODSREC goods;
    goodsPtr left;
    goodsPtr right;
} GOODS;

int menu(void);
void addTemporaryItems(itemPtr *itemRoot);
void clear(void);

ITEMREC getItemData(itemPtr itemRoot);
bool searchItem(itemPtr itemRoot, char itemID[], ITEMREC *found);
bool updateItem(itemPtr itemRoot, ITEMREC updatedItem);
bool checkItem(itemPtr itemRoot, char itemID[]);

void addItem(itemPtr *itemRoot, ITEMREC newItem);
void editItem(itemPtr itemRoot);
void displayItems(itemPtr itemRoot);

void addSale(salesPtr *salesRoot, SALESREC sale);
void recordSale(itemPtr itemRoot, salesPtr *salesRoot, int *saleCounter);
void displaySales(salesPtr salesRoot);

void addGoods(goodsPtr *goodsRoot, GOODSREC goods);
void recordGoods(itemPtr itemRoot, goodsPtr *goodsRoot, int *goodsCounter);
void displayGoods(goodsPtr goodsRoot);

int main(void) {
    itemPtr itemRoot = NULL;
    salesPtr salesRoot = NULL;
    goodsPtr goodsRoot = NULL;
    int choice, saleCounter = 100, goodsCounter = 100;
    addTemporaryItems(&itemRoot); // Uncomment to fill some items beforehand

    do {
        choice = menu();     
        switch(choice) {
            case 1: {
                ITEMREC newItem = getItemData(itemRoot);
                addItem(&itemRoot, newItem);
                break;
            }
            case 2: 
                editItem(itemRoot); 
                break;
            case 3: 
                recordSale(itemRoot, &salesRoot, &saleCounter); 
                break;
            case 4: 
                recordGoods(itemRoot, &goodsRoot, &goodsCounter); 
                break;
            case 5:
                clear();
                displaySales(salesRoot);
                printf("\nPress Enter to continue...");
                getchar();
                getchar();
                clear();
                break;
            case 6:
                clear();
                displayGoods(goodsRoot);
                printf("\nPress Enter to continue...");
                getchar();
                getchar();
                clear();
                break;
            case 7:
                clear();
                displayItems(itemRoot);
                printf("\nPress Enter to continue...");
                getchar();
                getchar();
                clear();
                break;
            case 8:
                printf("\nExiting the program..."); 
                break;
            default:
                printf("\nInvalid choice!");
        }
    } while(choice != 8);
    return 0;
}

// To make the code a little easier to implement in a Linux OS without editing the code too much
void clear(void) {
    system("cls"); // Windows
    //system("clear"); // Linux & Mac
}

void addTemporaryItems(itemPtr *iRoot) {
    ITEMREC items[10] = {
        {"a01", "MigueLigim", 12, 69000.96},
        {"b02", "Corned Beef", 30, 50},
        {"c03", "Marker", 50, 25},
        {"d04", "Eyeglasses", 10, 100},
        {"e05", "RainRainGoAway", 8, 42000.99},
        {"f06", "FranzBlorn", 1, 1234567.89},
        {"g07", "Volleyball", 10, 3699.99},
        {"h08", "Zachtoypats", 24, 69420.99},
        {"i09", "Pikachu", 10, 120},
        {"j10", "Cat", 1, 5000}
    };

    for (int i = 0; i < 10; i++) {
        addItem(iRoot, items[i]);
    }
}

int menu(void) {
    int choice;
    printf("\n--------| Casiwan Enterprises |--------");
    printf("\n1] Add New Item");
    printf("\n2] Edit Item Information");
    printf("\n3] Sales");
    printf("\n4] Goods Receipt");
    printf("\n5] Display Sales");
    printf("\n6] Display Goods Receipt");
    printf("\n7] Display All Items");
    printf("\n8] Exit");
    printf("\n----------------------------------------");
    printf("\nChoice: ");
    scanf("%d", &choice);
    return choice;
}

void addItem(itemPtr *iRoot, ITEMREC newItem) {
    itemPtr temp = malloc(sizeof(ITEM));
    temp->item = newItem;
    temp->left = temp->right = NULL;

    if (*iRoot == NULL) {
        *iRoot = temp;
        return;
    }

    itemPtr ptr = *iRoot, parent = NULL;
    while (ptr != NULL) {
        parent = ptr;
        if (strcmp(newItem.itemID, ptr->item.itemID) < 0)
            ptr = ptr->left;
        else if (strcmp(newItem.itemID, ptr->item.itemID) > 0)
            ptr = ptr->right;
        else {
            printf("\nError: Item ID already exists!");
            free(temp);
            return;
        }
    }

    if (strcmp(newItem.itemID, parent->item.itemID) < 0)
        parent->left = temp;
    else
        parent->right = temp;
}

void editItem(itemPtr iRoot) {
    char key[TAG], choice, option;
    ITEMREC found;

    clear();
    printf("Enter Item ID to edit: ");
    scanf("%s", key);
    getchar();

    if (!searchItem(iRoot, key, &found)) {
        do {
            printf("\nError: Item ID '%s' not found!\n", key);
            printf("\nWould you like to try again? (y/n): ");
            scanf(" %c", &choice);
            getchar();
            if (choice != 'y' && choice != 'Y') {
                clear();
                return;
            }
            clear();
            printf("Enter Item ID to edit: ");
            scanf("%s", key);
            getchar();
        } while (!searchItem(iRoot, key, &found));
    }

    printf("----------------------------------------");
    printf("\n%-20s %s", "Item ID:", found.itemID);
    printf("\n%-20s %s", "Name:", found.itemName);
    printf("\n%-20s %d", "Quantity:", found.quantity);
    printf("\n%-20s %.2f", "Current Price:", found.itemPrice);
    printf("\n----------------------------------------");

    printf("\nProceed to edit item? (y/n): ");
    scanf(" %c", &option);

    if (option == 'y' || option == 'Y') {
        printf("\nEnter New Name for Item: ");
        scanf("%s", &found.itemName);
        getchar();

        printf("Enter New Price: ");
        scanf("%f", &found.itemPrice);

        updateItem(iRoot, found);

        printf("\nItem updated successfully. Press Enter to continue...");
        getchar();
        getchar();
        clear();
    } else {
        clear();
        return;
    }
}

void displayItems(itemPtr iRoot) {
    if (iRoot == NULL)
        return;
    displayItems(iRoot->left);
    printf("\n----------------------------------------");
    printf("\n%-20s %s", "Item ID:", iRoot->item.itemID);
    printf("\n%-20s %s", "Name:", iRoot->item.itemName);
    printf("\n%-20s %d", "Quantity:", iRoot->item.quantity);
    printf("\n%-20s %.2f", "Price:", iRoot->item.itemPrice);
    printf("\n----------------------------------------");
    displayItems(iRoot->right);
}

void addSale(salesPtr *sRoot, SALESREC sale) {
    salesPtr temp = malloc(sizeof(SALES));
    salesPtr ptr, parent;
    ptr = *sRoot, parent = NULL;

    temp->sale = sale;
    temp->left = temp->right = NULL;

    if (*sRoot == NULL) {
        *sRoot = temp;
        return;
    }

    while (ptr != NULL) {
        parent = ptr;
        if (sale.transNo < ptr->sale.transNo)
            ptr = ptr->left;
        else
            ptr = ptr->right;
    }
    if (sale.transNo < parent->sale.transNo)
        parent->left = temp;
    else
        parent->right = temp;
}

void recordSale(itemPtr iRoot, salesPtr *salesRoot, int *saleCounter) {
    char key[TAG], choice, option;
    int quantity;
    ITEMREC foundItem;
    SALESREC sale;

    clear();
    printf("Enter Item ID to sell: ");
    scanf("%s", key);
    getchar();

    if (!searchItem(iRoot, key, &foundItem)) {
        do {
            printf("\nError: Item ID '%s' not found!", key);
            printf("\nWould you like to try again? (y/n): ");
            scanf(" %c", &choice);
            getchar();
            if (choice != 'y' && choice != 'Y') {
                clear();
                return;
            }
            clear();
            printf("Enter Item ID to sell: ");
            scanf("%s", key);
            getchar();
        } while (!searchItem(iRoot, key, &foundItem));
    }

    printf("----------------------------------------");
    printf("\n%-20s %s", "Item ID:", foundItem.itemID);
    printf("\n%-20s %s", "Name:", foundItem.itemName);
    printf("\n%-20s %d", "Stock available:", foundItem.quantity);
    printf("\n%-20s %.2f", "Price:", foundItem.itemPrice);
    printf("\n----------------------------------------");

    printf("\nProceed with the sale? (y/n): ");
    scanf(" %c", &option);

    if (option != 'y' && option != 'Y') {
        clear();
        return;
    }

    printf("\nEnter Amount Sold: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || foundItem.quantity < quantity) {
        printf("\nError: Invalid amount!");
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
        clear();
        return;
    }

    foundItem.quantity -= quantity;
    updateItem(iRoot, foundItem);

    sale.transNo = (*saleCounter)++;
    strcpy(sale.itemID, key);
    sale.quantitySold = quantity;
    addSale(salesRoot, sale);

    printf("\nSale recorded successfully. Press Enter to continue...");
    getchar();
    getchar();
    clear();
}

void displaySales(salesPtr sRoot) {
    if (sRoot == NULL) 
        return;
    displaySales(sRoot->left);
    printf("\n----------------------------------------");
    printf("\n%-20s %d", "Transaction Receipt:", sRoot->sale.transNo);
    printf("\n%-20s %s", "Item ID:", sRoot->sale.itemID);
    printf("\n%-20s %d", "Amount Sold:", sRoot->sale.quantitySold);
    printf("\n----------------------------------------");
    displaySales(sRoot->right);
}

void addGoods(goodsPtr *gRoot, GOODSREC goods) {
    goodsPtr temp = malloc(sizeof(GOODS));
    goodsPtr ptr = *gRoot, parent = NULL;

    temp->goods = goods;
    temp->left = temp->right = NULL;

    if (*gRoot == NULL) {
        *gRoot = temp;
        return;
    }

    while (ptr != NULL) {
        parent = ptr;
        if (goods.transNo < ptr->goods.transNo)
            ptr = ptr->left;
        else
            ptr = ptr->right;
    }
    if (goods.transNo < parent->goods.transNo)
        parent->left = temp;
    else
        parent->right = temp;
}

void recordGoods(itemPtr iRoot, goodsPtr *goodsRoot, int *goodsCounter) {
    char key[TAG], option, choice;
    int quantity;
    ITEMREC foundItem;
    GOODSREC goods;

    clear();
    printf("Enter Item ID to receive: ");
    scanf("%s", key);
    getchar();

    if (!searchItem(iRoot, key, &foundItem)) {
        do {
            printf("\nError: Item ID '%s' not found!\n", key);
            printf("Would you like to try again? (y/n): ");
            scanf(" %c", &choice);
            getchar();
            if (choice != 'y' && choice != 'Y') {
                clear();
                return;
            }
            clear();
            printf("Enter Item ID to receive: ");
            scanf("%s", key);
            getchar();
        } while (!searchItem(iRoot, key, &foundItem));
    }

    printf("----------------------------------------");
    printf("\n%-20s %s", "Item ID:", foundItem.itemID);
    printf("\n%-20s %s", "Name:", foundItem.itemName);
    printf("\n%-20s %d", "Current Qty:", foundItem.quantity);
    printf("\n%-20s %.2f", "Price:", foundItem.itemPrice);
    printf("\n----------------------------------------");

    printf("\nProceed to record goods? (y/n): ");
    scanf(" %c", &option);

    if (option != 'y' && option != 'Y') {
        clear();
        return;
    }

    printf("\nEnter Quantity Received: ");
    scanf("%d", &quantity);
    if (quantity <= 0) {
        printf("\nError: Invalid quantity");
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
        clear();
        return;
    }

    foundItem.quantity += quantity;
    updateItem(iRoot, foundItem);


    goods.transNo = (*goodsCounter)++;
    strcpy(goods.itemID, key);
    goods.quantityReceived = quantity;
    addGoods(goodsRoot, goods);

    printf("\nGoods receipt recorded successfully. Press Enter to continue...");
    getchar();
    getchar();
    clear();
}

void displayGoods(goodsPtr gRoot) {
    if (gRoot == NULL)
        return;
    displayGoods(gRoot->left);
    printf("\n----------------------------------------");
    printf("\n%-20s %d", "Transaction Receipt:", gRoot->goods.transNo);
    printf("\n%-20s %s", "Item ID:", gRoot->goods.itemID);
    printf("\n%-20s %d", "Amount Received:", gRoot->goods.quantityReceived);
    printf("\n----------------------------------------");
    displayGoods(gRoot->right);
}

ITEMREC getItemData(itemPtr iRoot) {
    ITEMREC item;
    char choice, option, input;
    bool found;

    do {
        clear();
        printf("Enter a 3 length combination of characters or numbers for Item ID\n> ");
        scanf("%s", item.itemID);
        getchar();

        if (strlen(item.itemID) != 3) {
            printf("\nError: Item ID must be exactly 3 characters.");
            printf("\nWould you like to try again? (y/n): ");
            scanf(" %c", &choice);
            if (choice != 'y' && choice != 'Y') {
                ITEMREC empty = {"", "", 0, 0};
                return empty;
            }
            getchar();
            continue;
        }

        found = checkItem(iRoot, item.itemID);

        if (found) {
            printf("\nError: Item ID '%s' already exists!\n", item.itemID);
            printf("Would you like to try again? (y/n): ");
            scanf(" %c", &choice);
            getchar();

            if (choice != 'y' && choice != 'Y') {
                ITEMREC empty = {"", "", 0, 0};
                return empty;
            }
        }
    } while (found || strlen(item.itemID) != 3);

    printf("Enter Item Name: ");
    fgets(item.itemName, sizeof(item.itemName), stdin);
    item.itemName[strcspn(item.itemName, "\n")] = '\0';

    printf("Enter Quantity: ");
    scanf("%d", &item.quantity);

    printf("Enter Selling Price: ");
    scanf("%f", &item.itemPrice);

    printf("\n----------------------------------------");
    printf("\n%-20s %s", "Item ID:", item.itemID);
    printf("\n%-20s %s", "Name:", item.itemName);
    printf("\n%-20s %d", "Quantity:", item.quantity);
    printf("\n%-20s %.2f", "Price:", item.itemPrice);
    printf("\n----------------------------------------");

    printf("\nConfirm adding this item? (y/n): ");
    scanf(" %c", &option);

    if (option != 'y' && option != 'Y') {
        printf("\nItem creation canceled. Press Enter to continue...");
        getchar();
        getchar();
        clear();
        ITEMREC empty = {"", "", 0, 0};
        return empty;
    }

    printf("\nItem successfully added. Press Enter to continue...");
    getchar();
    getchar();
    clear();
    return item;
}

bool searchItem(itemPtr iRoot, char itemID[], ITEMREC *result) {
    bool found = false;

    while (iRoot != NULL && !found) {
        int cmp = strcmp(itemID, iRoot->item.itemID);
        if (cmp == 0) {
            *result = iRoot->item;
            found = true;
        } else if (cmp < 0) {
            iRoot = iRoot->left;
        } else {
            iRoot = iRoot->right;
        }
    }
    return found;
}

bool updateItem(itemPtr iRoot, ITEMREC updatedItem) {
    bool update = false;

    while (iRoot != NULL && !update) {
        int cmp = strcmp(updatedItem.itemID, iRoot->item.itemID);
        if (cmp == 0) {
            iRoot->item = updatedItem;
            update = true;
        } else if (cmp < 0) {
            iRoot = iRoot->left;
        } else {
            iRoot = iRoot->right;
        }
    }
    return update;
}

bool checkItem(itemPtr iRoot, char itemID[]) {
    bool found = false;

    while (iRoot != NULL && !found) {
        int cmp = strcmp(itemID, iRoot->item.itemID);
        if (cmp == 0) {
            found = true;
        } else if (cmp < 0) {
            iRoot = iRoot->left;
        } else {
            iRoot = iRoot->right;
        }
    }
    return found;
}
