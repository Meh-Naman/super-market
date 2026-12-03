
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[30];
    float price;
    int stock;
    struct Product *next;
};

struct Cart {
    int id;
    int qty;
};

struct Product *head = NULL;

/* Search product by ID */
struct Product* search(int id) {
    struct Product *temp = head;

    while (temp != NULL) {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }
    return NULL;
}

/* Add product */
void addProduct() {
    struct Product *newNode, *temp;

    newNode = (struct Product*)malloc(sizeof(struct Product));

    if (newNode == NULL) {
        printf("Memory error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &newNode->id);

    if (search(newNode->id) != NULL) {
        printf("Product ID already exists!\n");
        free(newNode);
        return;
    }

    printf("Enter Product Name: ");
    scanf(" %29[^\n]", newNode->name);

    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    printf("Enter Stock: ");
    scanf("%d", &newNode->stock);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Product Added Successfully!\n");
}

/* Add multiple products */
void addMultiple() {
    int n, i;

    printf("How many products? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nProduct %d\n", i + 1);
        addProduct();
    }
}

/* Display inventory */
void display() {
    struct Product *temp = head;

    if (temp == NULL) {
        printf("Inventory is empty!\n");
        return;
    }

    printf("\n========== INVENTORY ==========\n");
    printf("ID\tNAME\t\tPRICE\tSTOCK\n");

    while (temp != NULL) {
        printf("%d\t%-15s %.2f\t%d\n",
               temp->id, temp->name,
               temp->price, temp->stock);

        temp = temp->next;
    }
}

/* Search product */
void searchProduct() {
    int id;
    struct Product *p;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    p = search(id);

    if (p == NULL) {
        printf("Product Not Found!\n");
    } else {
        printf("\nProduct Found!\n");
        printf("Name: %s\n", p->name);
        printf("Price: %.2f\n", p->price);
        printf("Stock: %d\n", p->stock);
    }
}

/* Update product */
void updateProduct() {
    int id;
    struct Product *p;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    p = search(id);

    if (p == NULL) {
        printf("Product Not Found!\n");
        return;
    }

    printf("Enter New Price: ");
    scanf("%f", &p->price);

    printf("Enter New Stock: ");
    scanf("%d", &p->stock);

    printf("Product Updated!\n");
}

/* Delete product */
void deleteProduct() {
    int id;
    struct Product *temp = head;
    struct Product *prev = NULL;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Product Not Found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("Product Deleted!\n");
}

/* Bubble sort by price */
void sortProducts() {
    struct Product *i, *j;
    int id, stock;
    char name[30];
    float price;

    if (head == NULL || head->next == NULL) {
        printf("Not enough products to sort.\n");
        return;
    }

    for (i = head; i->next != NULL; i = i->next) {
        for (j = head; j->next != NULL; j = j->next) {

            if (j->price > j->next->price) {

                id = j->id;
                j->id = j->next->id;
                j->next->id = id;

                strcpy(name, j->name);
                strcpy(j->name, j->next->name);
                strcpy(j->next->name, name);

                price = j->price;
                j->price = j->next->price;
                j->next->price = price;

                stock = j->stock;
                j->stock = j->next->stock;
                j->next->stock = stock;
            }
        }
    }

    printf("Products sorted by price!\n");
    display();
}

/* Add products to cart */
void addToCart(struct Cart cart[], int *count) {
    int id, qty, i;
    struct Product *p;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    p = search(id);

    if (p == NULL) {
        printf("Product Not Found!\n");
        return;
    }

    printf("Available Stock: %d\n", p->stock);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    if (qty <= 0 || qty > p->stock) {
        printf("Invalid Quantity!\n");
        return;
    }

    for (i = 0; i < *count; i++) {
        if (cart[i].id == id) {
            if (cart[i].qty + qty > p->stock) {
                printf("Not enough stock!\n");
                return;
            }

            cart[i].qty += qty;
            printf("Cart Updated!\n");
            return;
        }
    }

    if (*count >= 50) {
        printf("Cart is full!\n");
        return;
    }

    cart[*count].id = id;
    cart[*count].qty = qty;
    (*count)++;

    printf("Added To Cart!\n");
}

/* View cart */
void viewCart(struct Cart cart[], int count) {
    int i;
    float total = 0;
    struct Product *p;

    printf("\n========== SHOPPING CART ==========\n");

    for (i = 0; i < count; i++) {
        p = search(cart[i].id);

        if (p != NULL) {
            float amount = p->price * cart[i].qty;

            printf("%s x %d = Rs. %.2f\n",
                   p->name, cart[i].qty, amount);

            total += amount;
        }
    }

    printf("Subtotal: Rs. %.2f\n", total);
}

/* Generate bill */
void checkout(struct Cart cart[], int *count) {
    int i;
    float total = 0, gst, grandTotal;
    struct Product *p;

    if (*count == 0) {
        printf("Cart is Empty!\n");
        return;
    }

    for (i = 0; i < *count; i++) {
        p = search(cart[i].id);

        if (p == NULL || cart[i].qty > p->stock) {
            printf("Stock changed. Checkout cancelled!\n");
            return;
        }
    }

    printf("\n====================================\n");
    printf("          SUPERMARKET BILL          \n");
    printf("====================================\n");

    for (i = 0; i < *count; i++) {
        p = search(cart[i].id);

        if (p != NULL) {
            float amount = p->price * cart[i].qty;

            printf("%-15s x %d = Rs. %.2f\n",
                   p->name, cart[i].qty, amount);

            total += amount;
        }
    }

    gst = total * 0.05f;
    grandTotal = total + gst;

    printf("------------------------------------\n");
    printf("Subtotal : Rs. %.2f\n", total);
    printf("GST 5%%   : Rs. %.2f\n", gst);
    printf("Total    : Rs. %.2f\n", grandTotal);
    printf("====================================\n");
    printf("       THANK YOU! VISIT AGAIN       \n");

    for (i = 0; i < *count; i++) {
        p = search(cart[i].id);

        if (p != NULL)
            p->stock -= cart[i].qty;
    }

    *count = 0;
}

/* Main menu */
int main() {
    struct Cart cart[50];
    int count = 0;
    int choice;

    do {
        printf("\n");
        printf("====================================\n");
        printf("     SMART SUPERMARKET SYSTEM       \n");
        printf("====================================\n");
        printf("1. Add Product\n");
        printf("2. Add Multiple Products\n");
        printf("3. Display Inventory\n");
        printf("4. Search Product\n");
        printf("5. Update Product\n");
        printf("6. Delete Product\n");
        printf("7. Sort Products By Price\n");
        printf("8. Add To Cart\n");
        printf("9. View Cart\n");
        printf("10. Generate Bill\n");
        printf("0. Exit\n");
        printf("------------------------------------\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                addMultiple();
                break;

            case 3:
                display();
                break;

            case 4:
                searchProduct();
                break;

            case 5:
                updateProduct();
                break;

            case 6:
                deleteProduct();
                break;

            case 7:
                sortProducts();
                break;

            case 8:
                addToCart(cart, &count);
                break;

            case 9:
                viewCart(cart, count);
                break;

            case 10:
                checkout(cart, &count);
                break;

            case 0:
                printf("Exiting System...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    /* Free all linked-list nodes */
    while (head != NULL) {
        struct Product *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
