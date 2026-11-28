#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "inventory.txt"
#define TEMP_FILE "inventory.tmp"
#define MAX_PRODUCTS 500
#define NAME_LEN 50
#define LOW_STOCK_LIMIT 5

typedef struct {
    int id;
    char name[NAME_LEN];
    int quantity;
    float price;
} Product;

int loadProducts(Product products[]) {
    FILE *fp = fopen(DATA_FILE, "r");
    int count = 0;

    if (fp == NULL) return 0;

    while (count < MAX_PRODUCTS &&
           fscanf(fp, "%d|%49[^|]|%d|%f\n",
                  &products[count].id, products[count].name,
                  &products[count].quantity, &products[count].price) == 4) {
        count++;
    }

    fclose(fp);
    return count;
}

int saveProducts(Product products[], int count) {
    FILE *fp = fopen(TEMP_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Error: Could not save inventory.\n");
        return 0;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d|%.2f\n", products[i].id,
                products[i].name, products[i].quantity, products[i].price);
    }
    fclose(fp);

    if (remove(DATA_FILE) != 0 && count > 0) {
        /* The data file may not exist on the first save. */
    }
    if (rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Error: Could not replace inventory file.\n");
        return 0;
    }
    return 1;
}

int readInt(const char *prompt) {
    char line[100], extra;
    int value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) return 0;
        if (sscanf(line, "%d %c", &value, &extra) == 1) return value;
        printf("Please enter a valid whole number.\n");
    }
}

float readFloat(const char *prompt) {
    char line[100], extra;
    float value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) return 0.0f;
        if (sscanf(line, "%f %c", &value, &extra) == 1 && value >= 0)
            return value;
        printf("Please enter a valid non-negative price.\n");
    }
}

void readName(char name[]) {
    printf("Enter product name: ");
    if (fgets(name, NAME_LEN, stdin) == NULL) {
        name[0] = '\0';
        return;
    }
    name[strcspn(name, "\n")] = '\0';
}

int findProduct(Product products[], int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (products[i].id == id) return i;
    }
    return -1;
}

void addProduct(void) {
    Product products[MAX_PRODUCTS], p;
    int count = loadProducts(products);

    if (count >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    p.id = readInt("Enter product ID: ");
    if (findProduct(products, count, p.id) != -1) {
        printf("That product ID already exists.\n");
        return;
    }

    readName(p.name);
    if (strlen(p.name) == 0 || strchr(p.name, '|') != NULL) {
        printf("Name cannot be empty or contain the | character.\n");
        return;
    }

    p.quantity = readInt("Enter quantity: ");
    if (p.quantity < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }
    p.price = readFloat("Enter price per unit: ");

    products[count] = p;
    if (saveProducts(products, count + 1))
        printf("Product added successfully.\n");
}

void displayProducts(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products), i;

    if (count == 0) {
        printf("No products found in inventory.\n");
        return;
    }

    printf("\n%-8s %-25s %-12s %-12s\n", "ID", "NAME", "QUANTITY", "PRICE");
    printf("-------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-8d %-25s %-12d %-12.2f\n",
               products[i].id, products[i].name,
               products[i].quantity, products[i].price);
    }
}

void searchProduct(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products);
    int id = readInt("Enter product ID to search: ");
    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("\nProduct found\nID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n",
           products[index].id, products[index].name,
           products[index].quantity, products[index].price);
}

void updateProduct(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products);
    int id = readInt("Enter product ID to update: ");
    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Enter the new details.\n");
    readName(products[index].name);
    if (strlen(products[index].name) == 0 ||
        strchr(products[index].name, '|') != NULL) {
        printf("Invalid name. Update cancelled.\n");
        return;
    }

    products[index].quantity = readInt("Enter new quantity: ");
    if (products[index].quantity < 0) {
        printf("Quantity cannot be negative. Update cancelled.\n");
        return;
    }
    products[index].price = readFloat("Enter new price per unit: ");

    if (saveProducts(products, count))
        printf("Product updated successfully.\n");
}

void deleteProduct(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products);
    int id = readInt("Enter product ID to delete: ");
    int index = findProduct(products, count, id);
    int i;

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    for (i = index; i < count - 1; i++)
        products[i] = products[i + 1];

    if (saveProducts(products, count - 1))
        printf("Product deleted successfully.\n");
}

void showInventoryValue(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products), i;
    double total = 0.0;

    for (i = 0; i < count; i++)
        total += (double)products[i].quantity * products[i].price;

    printf("Total inventory value: %.2f\n", total);
}

void showLowStock(void) {
    Product products[MAX_PRODUCTS];
    int count = loadProducts(products), i, found = 0;

    printf("\nProducts with stock at or below %d:\n", LOW_STOCK_LIMIT);
    for (i = 0; i < count; i++) {
        if (products[i].quantity <= LOW_STOCK_LIMIT) {
            printf("ID: %d | Name: %s | Quantity: %d\n",
                   products[i].id, products[i].name, products[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("No low-stock products.\n");
}

int main(void) {
    int choice;

    do {
        printf("\n========== INVENTORY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Calculate Total Inventory Value\n");
        printf("7. Show Low-Stock Products\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: showInventoryValue(); break;
            case 7: showLowStock(); break;
            case 0: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
