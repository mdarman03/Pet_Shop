#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>


struct Product
{
    int id;
    char name[30];
    char category[20];
    float price;
    int quantity;
};

struct Customer
{
    char name[50];
    char phone[20];
    char membership[20];
    char petType[20];
};

struct Customer customer;


float billSubtotal = 0.0;
float billDiscount = 0.0;
float billVAT = 0.0;
float billNetPayable = 0.0;
float billPetDiscount = 0.0;
char paymentMethod[20];
int receiptCounter = 1001;


void displayProducts(struct Product products[], int n);
void searchProduct(struct Product products[], int n);
void customerInformation();
int purchaseProduct(struct Product products[], int n, int id, int quantity);
float shoppingCart(struct Product products[], int n);
float calculateDiscount(float subtotal, char membership[]);
float calculatePetDiscount(float subtotal, char category[], int cartProducts[], int cartCount, struct Product products[], int n);
float calculateVAT(float amountAfterDiscount);
void generateBill();
void saveReceipt();
void salesHistory();
void restockProduct(struct Product products[], int n);
void displayInventory(struct Product products[], int n);
void paymentMethodInput();
void lowStockAlert(struct Product products[], int n);
void displayCategoryWise(struct Product products[], int n);
void displayMenu();


void displayProducts(struct Product products[], int n)
{
    int i;

    printf("\n================ PET SHOP PRODUCTS ================\n");
    printf("ID\tName\t\tCategory\tPrice\tStock\n");
    printf("----------------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        if(products[i].quantity == 0)
        {
            printf("%d\t%-15s %-15s %.2f\tOut of Stock\n",
                   products[i].id,
                   products[i].name,
                   products[i].category,
                   products[i].price);
        }
        else
        {
            printf("%d\t%-15s %-15s %.2f\t%d\n",
                   products[i].id,
                   products[i].name,
                   products[i].category,
                   products[i].price,
                   products[i].quantity);
        }
    }
    printf("====================================================\n");
}


void searchProduct(struct Product products[], int n)
{
    int choice;
    int id;
    char name[30];
    int i;
    int found = 0;

    printf("\n===== SEARCH PRODUCT =====\n");
    printf("1. Search by Product ID\n");
    printf("2. Search by Product Name\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        printf("Enter Product ID: ");
        scanf("%d", &id);

        for(i = 0; i < n; i++)
        {
            if(products[i].id == id)
            {
                printf("\nProduct Found!\n");
                printf("ID: %d\n", products[i].id);
                printf("Name: %s\n", products[i].name);
                printf("Category: %s\n", products[i].category);
                printf("Price: %.2f\n", products[i].price);
                printf("Stock: %d\n", products[i].quantity);
                found = 1;
                break;
            }
        }
    }
    else if(choice == 2)
    {
        printf("Enter Product Name: ");
        getchar();
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        for(i = 0; i < n; i++)
        {
            if(strcmp(products[i].name, name) == 0)
            {
                printf("\nProduct Found!\n");
                printf("ID: %d\n", products[i].id);
                printf("Name: %s\n", products[i].name);
                printf("Category: %s\n", products[i].category);
                printf("Price: %.2f\n", products[i].price);
                printf("Stock: %d\n", products[i].quantity);
                found = 1;
                break;
            }
        }
    }
    else
    {
        printf("\nInvalid choice!\n");
        return;
    }

    if(found == 0)
    {
        printf("\nProduct not found!\n");
    }
}


void customerInformation()
{
    getchar();

    printf("\n===== CUSTOMER INFORMATION =====\n");


    do {
        printf("Enter Customer Name: ");
        fgets(customer.name, sizeof(customer.name), stdin);
        customer.name[strcspn(customer.name, "\n")] = '\0';

        if(strlen(customer.name) == 0)
        {
            printf("Name cannot be empty! Please enter again.\n");
        }
    } while(strlen(customer.name) == 0);

    printf("Enter Phone Number: ");
    fgets(customer.phone, sizeof(customer.phone), stdin);
    customer.phone[strcspn(customer.phone, "\n")] = '\0';

    printf("Enter Membership Number (Press Enter if none): ");
    fgets(customer.membership, sizeof(customer.membership), stdin);
    customer.membership[strcspn(customer.membership, "\n")] = '\0';

    printf("Enter Pet Type (Dog, Cat, Bird, Fish, Rabbit, etc.): ");
    fgets(customer.petType, sizeof(customer.petType), stdin);
    customer.petType[strcspn(customer.petType, "\n")] = '\0';

    printf("\n===== CUSTOMER DETAILS =====\n");
    printf("Customer Name: %s\n", customer.name);
    printf("Phone Number: %s\n", customer.phone);
    printf("Membership Number: %s\n", customer.membership);
    printf("Pet Type: %s\n", customer.petType);
}


int purchaseProduct(struct Product products[], int n, int id, int quantity)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(products[i].id == id)
        {
            if(quantity <= 0)
            {
                printf("Invalid quantity! Quantity must be positive.\n");
                return 0;
            }

            if(quantity > products[i].quantity)
            {
                printf("Not enough stock available!\n");
                printf("Available stock: %d\n", products[i].quantity);
                return 0;
            }

            products[i].quantity -= quantity;

            printf("\nPurchase successful!\n");
            printf("Product: %s\n", products[i].name);
            printf("Quantity: %d\n", quantity);
            printf("Total Price: %.2f\n", products[i].price * quantity);
            printf("Remaining Stock: %d\n", products[i].quantity);

            return 1;
        }
    }

    printf("\nProduct not found!\n");
    return 0;
}


float shoppingCart(struct Product products[], int n)
{
    int cartID[20];
    int cartQuantity[20];
    int cartCategory[20];
    int cartCount = 0;
    int id, quantity, i, j, found;
    float grandTotal = 0;
    char choice;

    printf("\n========== SHOPPING CART ==========\n");

    do
    {
        printf("\nEnter Product ID: ");
        scanf("%d", &id);

        found = 0;

        for(i = 0; i < n; i++)
        {
            if(products[i].id == id)
            {
                found = 1;

                printf("Product: %s\n", products[i].name);
                printf("Category: %s\n", products[i].category);
                printf("Price: %.2f\n", products[i].price);
                printf("Available Stock: %d\n", products[i].quantity);

                printf("Enter Quantity: ");
                scanf("%d", &quantity);

                if(quantity <= 0)
                {
                    printf("Invalid quantity! Quantity must be positive.\n");
                }
                else if(quantity > products[i].quantity)
                {
                    printf("Not enough stock available!\n");
                    printf("Available stock: %d\n", products[i].quantity);
                }
                else
                {
                    int alreadyInCart = 0;

                    for(j = 0; j < cartCount; j++)
                    {
                        if(cartID[j] == id)
                        {
                            cartQuantity[j] += quantity;
                            alreadyInCart = 1;
                            break;
                        }
                    }

                    if(!alreadyInCart && cartCount < 20)
                    {
                        cartID[cartCount] = id;
                        cartQuantity[cartCount] = quantity;

                        cartCount++;
                    }

                    products[i].quantity -= quantity;

                    printf("Added to cart successfully!\n");
                }

                break;
            }
        }

        if(!found)
        {
            printf("Product not found!\n");
        }

        printf("\nAdd another product? (Y/N): ");
        scanf(" %c", &choice);

    } while(choice == 'Y' || choice == 'y');

    printf("\n=========== CART SUMMARY ===========\n");
    printf("Product\t\tQuantity\tUnit Price\tTotal\n");
    printf("-----------------------------------------------\n");

    for(i = 0; i < cartCount; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(products[j].id == cartID[i])
            {
                float total = products[j].price * cartQuantity[i];
                grandTotal += total;

                printf("%-15s\t%d\t\t%.2f\t\t%.2f\n",
                       products[j].name,
                       cartQuantity[i],
                       products[j].price,
                       total);
                break;
            }
        }
    }

    printf("-----------------------------------------------\n");
    printf("Grand Total = %.2f\n", grandTotal);
    printf("===============================================\n");



    return grandTotal;
}


float calculateDiscount(float subtotal, char membership[])
{
    float discount = 0.0;


    if(strlen(membership) > 0)
    {
        discount = subtotal * 0.05;
        printf("Membership Discount (5%%): %.2f\n", discount);
    }
    else
    {
        printf("No membership discount applied.\n");
    }

    return discount;
}


float calculatePetDiscount(float subtotal, char category[], int cartProducts[], int cartCount, struct Product products[], int n)
{
    float discount = 0.0;
    int i, j;
    int sameCategory = 1;
    char firstCategory[20] = "";

    if(cartCount == 0)
        return 0;


    for(j = 0; j < n; j++)
    {
        if(products[j].id == cartProducts[0])
        {
            strcpy(firstCategory, products[j].category);
            break;
        }
    }


    for(i = 1; i < cartCount; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(products[j].id == cartProducts[i])
            {
                if(strcmp(products[j].category, firstCategory) != 0)
                {
                    sameCategory = 0;
                    break;
                }
            }
        }
        if(!sameCategory)
            break;
    }

    if(sameCategory && cartCount > 0)
    {
        discount = subtotal * 0.05;
        printf("Pet Category Discount (5%%): %.2f (All products are %s category)\n", discount, firstCategory);
    }
    else
    {
        printf("No pet category discount applied.\n");
    }

    return discount;
}


float calculateVAT(float amountAfterDiscount)
{

    return amountAfterDiscount * 0.05;
}


void generateBill()
{
    printf("\n============================================\n");
    printf("              PET SHOP RECEIPT\n");
    printf("============================================\n");
    printf("Customer Name    : %s\n", customer.name);
    printf("Phone Number     : %s\n", customer.phone);
    printf("Membership No.   : %s\n", customer.membership);
    printf("Pet Type         : %s\n", customer.petType);
    printf("Payment Method   : %s\n", paymentMethod);
    printf("--------------------------------------------\n");
    printf("Subtotal         : %.2f\n", billSubtotal);
    printf("Member Discount  : %.2f\n", billDiscount);
    printf("Pet Discount     : %.2f\n", billPetDiscount);
    printf("VAT (5%%)         : %.2f\n", billVAT);
    printf("--------------------------------------------\n");
    printf("NET PAYABLE      : %.2f\n", billNetPayable);
    printf("============================================\n");
}


void saveReceipt()
{
    char filename[50];
    sprintf(filename, "Receipt_%d.txt", receiptCounter++);

    FILE *file = fopen(filename, "w");

    if(file == NULL)
    {
        printf("Could not save receipt!\n");
        return;
    }

    fprintf(file, "\n============================================\n");
    fprintf(file, "              PET SHOP RECEIPT\n");
    fprintf(file, "============================================\n");
    fprintf(file, "Customer Name    : %s\n", customer.name);
    fprintf(file, "Phone Number     : %s\n", customer.phone);
    fprintf(file, "Membership No.   : %s\n", customer.membership);
    fprintf(file, "Pet Type         : %s\n", customer.petType);
    fprintf(file, "Payment Method   : %s\n", paymentMethod);
    fprintf(file, "--------------------------------------------\n");
    fprintf(file, "Subtotal         : %.2f\n", billSubtotal);
    fprintf(file, "Member Discount  : %.2f\n", billDiscount);
    fprintf(file, "Pet Discount     : %.2f\n", billPetDiscount);
    fprintf(file, "VAT (5%%)         : %.2f\n", billVAT);
    fprintf(file, "--------------------------------------------\n");
    fprintf(file, "NET PAYABLE      : %.2f\n", billNetPayable);
    fprintf(file, "============================================\n");

    fclose(file);
    printf("\nReceipt saved successfully as %s\n", filename);


    FILE *history = fopen("SalesHistory.txt", "a");
    if(history != NULL)
    {
        time_t t;
        time(&t);
        fprintf(history, "\n============================================\n");
        fprintf(history, "Sale on: %s", ctime(&t));
        fprintf(history, "Customer: %s\n", customer.name);
        fprintf(history, "Net Payable: %.2f\n", billNetPayable);
        fprintf(history, "============================================\n");
        fclose(history);
        printf("SalesHistory.txt updated successfully.\n");
    }
}


void salesHistory()
{
    FILE *file = fopen("SalesHistory.txt", "r");
    char line[200];

    if(file == NULL)
    {
        printf("\nNo sales history found.\n");
        return;
    }

    printf("\n=========== SALES HISTORY ===========\n");

    while(fgets(line, sizeof(line), file) != NULL)
    {
        printf("%s", line);
    }

    printf("=====================================\n");

    fclose(file);
}


void paymentMethodInput()
{
    int choice;

    printf("\n===== PAYMENT METHOD =====\n");
    printf("1. Cash\n");
    printf("2. Card\n");
    printf("3. Mobile Banking\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            strcpy(paymentMethod, "Cash");
            break;
        case 2:
            strcpy(paymentMethod, "Card");
            break;
        case 3:
            strcpy(paymentMethod, "Mobile Banking");
            break;
        default:
            printf("Invalid choice! Defaulting to Cash.\n");
            strcpy(paymentMethod, "Cash");
    }

    printf("Payment Method Selected: %s\n", paymentMethod);
}


void restockProduct(struct Product products[], int n)
{
    int id, quantity, i;

    printf("\n===== RESTOCK PRODUCT =====\n");
    printf("Enter Product ID to restock: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(products[i].id == id)
        {
            printf("Product: %s\n", products[i].name);
            printf("Current Stock: %d\n", products[i].quantity);
            printf("Enter quantity to add: ");
            scanf("%d", &quantity);

            if(quantity <= 0)
            {
                printf("Invalid quantity! Must be positive.\n");
                return;
            }

            products[i].quantity += quantity;
            printf("Stock updated! New stock: %d\n", products[i].quantity);
            return;
        }
    }

    printf("Product not found!\n");
}


void displayInventory(struct Product products[], int n)
{
    displayProducts(products, n);
}


void lowStockAlert(struct Product products[], int n)
{
    int i;
    int hasLowStock = 0;

    printf("\n===== LOW STOCK ALERT =====\n");
    printf("Products with stock less than 5:\n");
    printf("-----------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        if(products[i].quantity < 5 && products[i].quantity > 0)
        {
            printf("ID: %d | Name: %s | Stock: %d\n",
                   products[i].id, products[i].name, products[i].quantity);
            hasLowStock = 1;
        }
        else if(products[i].quantity == 0)
        {
            printf("ID: %d | Name: %s | OUT OF STOCK\n",
                   products[i].id, products[i].name);
            hasLowStock = 1;
        }
    }

    if(!hasLowStock)
    {
        printf("All products have sufficient stock.\n");
    }
    printf("===============================================\n");
}


void displayCategoryWise(struct Product products[], int n)
{
    int i, j;
    char categories[10][20] = {"Dog", "Cat", "Bird", "Fish", "Rabbit"};
    int found;

    printf("\n===== CATEGORY-WISE PRODUCT VIEW =====\n");

    for(i = 0; i < 5; i++)
    {
        found = 0;
        printf("\n--- %s Category ---\n", categories[i]);
        printf("ID\tName\t\tPrice\tStock\n");
        printf("----------------------------------------\n");

        for(j = 0; j < n; j++)
        {
            if(strcmp(products[j].category, categories[i]) == 0)
            {
                found = 1;
                if(products[j].quantity == 0)
                {
                    printf("%d\t%-15s %.2f\tOut of Stock\n",
                           products[j].id, products[j].name, products[j].price);
                }
                else
                {
                    printf("%d\t%-15s %.2f\t%d\n",
                           products[j].id, products[j].name,
                           products[j].price, products[j].quantity);
                }
            }
        }

        if(!found)
        {
            printf("No products in this category.\n");
        }
    }
}

void displayMenu()
{
    printf("\n========== PET SHOP MANAGEMENT SYSTEM ==========\n");
    printf("1. Display Products\n");
    printf("2. Search Product\n");
    printf("3. Purchase Products\n");
    printf("4. Restock Product\n");
    printf("5. View Inventory\n");
    printf("6. View Sales History\n");
    printf("7. Low Stock Alert\n");
    printf("8. Category-wise Product View\n");
    printf("9. Exit\n");
    printf("================================================\n");
    printf("Enter your choice: ");
}

int main()
{
    struct Product products[10] =
    {
        {101, "Dog Food", "Dog", 850.00, 20},
        {102, "Cat Food", "Cat", 750.00, 15},
        {103, "Bird Food", "Bird", 300.00, 25},
        {104, "Fish Food", "Fish", 250.00, 30},
        {105, "Dog Collar", "Dog", 450.00, 10},
        {106, "Cat Toy", "Cat", 350.00, 12},
        {107, "Bird Cage", "Bird", 1200.00, 5},
        {108, "Fish Tank", "Fish", 2000.00, 8},
        {109, "Rabbit Food", "Rabbit", 500.00, 18},
        {110, "Dog Shampoo", "Dog", 600.00, 10}
    };

    int choice;
    float subtotal = 0;
    float amountAfterDiscount;
    int cartProducts[20];
    int cartCount = 0;

    do
    {
        displayMenu();
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                displayProducts(products, 10);
                break;

            case 2:
                searchProduct(products, 10);
                break;

            case 3:

                customerInformation();


                subtotal = shoppingCart(products, 10);


                paymentMethodInput();


                printf("\n===== DISCOUNT CALCULATION =====\n");
                billDiscount = calculateDiscount(subtotal, customer.membership);
                amountAfterDiscount = subtotal - billDiscount;

                billPetDiscount = 0;
                if(strlen(customer.petType) > 0)
                {

                    billPetDiscount = subtotal * 0.05;
                    printf("Pet Category Discount (5%%): %.2f\n", billPetDiscount);
                    amountAfterDiscount -= billPetDiscount;
                }

                billSubtotal = subtotal;


                billVAT = calculateVAT(amountAfterDiscount);
                billNetPayable = amountAfterDiscount + billVAT;

                printf("\n===== FINAL BILL SUMMARY =====\n");
                printf("Subtotal = %.2f\n", billSubtotal);
                printf("Member Discount = %.2f\n", billDiscount);
                printf("Pet Discount = %.2f\n", billPetDiscount);
                printf("VAT (5%%) = %.2f\n", billVAT);
                printf("Net Payable = %.2f\n", billNetPayable);


                generateBill();


                saveReceipt();
                break;

            case 4:
                restockProduct(products, 10);
                break;

            case 5:
                displayInventory(products, 10);
                break;

            case 6:
                salesHistory();
                break;

            case 7:
                lowStockAlert(products, 10);
                break;

            case 8:
                displayCategoryWise(products, 10);
                break;

            case 9:
                printf("\nThank You for Using Pet Shop Management System.\n");
                printf("Have a great day!\n");
                break;

            default:
                printf("\nInvalid choice! Please enter a number between 1 and 9.\n");
        }

    } while(choice != 9);

    return 0;
}
