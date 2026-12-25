#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define FILE_NAME "inventory.dat"

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int productCount = 0;


void loadInventory();
void saveInventory();
void addProduct();
void viewProducts();
void searchProduct();
void updateProduct();
void deleteProduct();

int main() {
    int choice;
    loadInventory();

    while (1) {
        printf("\n=== INVENTORY MANAGEMENT SYSTEM ===\n");
        printf("1. Add Product\n");
        printf("2. View All Products\n");
        printf("3. Search Product by ID\n");
        printf("4. Update Product Stock/Price\n");
        printf("5. Delete Product\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6:
                saveInventory();
                printf("Inventory saved. Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

void loadInventory() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) return; // File doesn't exist yet

    fread(&productCount, sizeof(int), 1, file);
    fread(inventory, sizeof(Product), productCount, file);
    fclose(file);
}

void saveInventory() {
    FILE *file = fopen(FILE_NAME, "wb");
    if (file == NULL) {
        printf("Error saving inventory!\n");
        return;
    }
    fwrite(&productCount, sizeof(int), 1, file);
    fwrite(inventory, sizeof(Product), productCount, file);
    fclose(file);
}

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }

    Product p;
    printf("Enter Product ID: ");
    scanf("%d", &p.id);

    // Check for duplicate ID
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == p.id) {
            printf("Error: Product ID already exists!\n");
            return;
        }
    }

    printf("Enter Product Name: ");
    scanf(" %[^\n]", p.name); // Reads string with spaces
    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);
    printf("Enter Price: ");
    scanf("%f", &p.price);

    inventory[productCount++] = p;
    saveInventory();
    printf("Product added successfully!\n");
}

void viewProducts() {
    if (productCount == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    printf("\n%-10s %-25s %-12s %-10s\n", "ID", "Name", "Quantity", "Price");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf("%-10d %-25s %-12d %-10.2f\n", 
               inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void searchProduct() {
    int id;
    printf("Enter Product ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            printf("\nProduct Found:\n");
            printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f\n",
                   inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
            return;
        }
    }
    printf("Product with ID %d not found.\n", id);
}

void updateProduct() {
    int id;
    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            printf("Current Quantity: %d | Enter New Quantity: ", inventory[i].quantity);
            scanf("%d", &inventory[i].quantity);
            printf("Current Price: %.2f | Enter New Price: ", inventory[i].price);
            scanf("%f", &inventory[i].price);
            saveInventory();
            printf("Product updated successfully!\n");
            return;
        }
    }
    printf("Product with ID %d not found.\n", id);
}

void deleteProduct() {
    int id;
    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            for (int j = i; j < productCount - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            productCount--;
            saveInventory();
            printf("Product deleted successfully!\n");
            return;
        }
    }
    printf("Product with ID %d not found.\n", id);
}
