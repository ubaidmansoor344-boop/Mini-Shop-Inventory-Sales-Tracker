#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>
#define MAX_PRODUCTS 100
#define LOW_STOCK 5
#define MAX_STOCK 1000000
#define MAX_PRICE 1000000.0
struct Product {
    int id;
    char name[50];
    double price;
    int stock;
};
struct Sale {
    char date[50];
    int id;
    char name[50];
    int quantity;
    double total;
};
struct Product products[MAX_PRODUCTS];
int count = 0;
int readLine(char text[], int size) {
    int ch;
    char *end;
    if (fgets(text, size, stdin) == NULL) {
    return 0;
    }
    end = strchr(text, '\n');
    if (end != NULL) {
    *end = '\0';
    } else {
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
text[0] = '\0';
    }
    return 1;
}
int readInt(const char *prompt, int min, int max, int *value) {
    char line[100];
    char *end;
    long number;
    while (1) {
    printf("%s", prompt);
    if (!readLine(line, sizeof(line))) {
    return 0;
    }
    errno = 0;
    number = strtol(line, &end, 10);
    if (end != line && errno != ERANGE) {
    while (isspace((unsigned char)*end)) {
    end++;
    }
    if (*end == '\0' && number >= min && number <= max) {
    *value = (int)number;
    return 1;
    }
    }
    printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}
int readPrice(double *price) {
    char line[100];
    char *end;
    double value;
    while (1) {
    printf("Enter Product Price: Rs. ");
    if (!readLine(line, sizeof(line))) {
    return 0;
    }
    value = strtod(line, &end);
    if (end != line) {
    while (isspace((unsigned char)*end)) {
    end++;
    }
    if (*end == '\0' && value >= 0.01 && value <= MAX_PRICE) {
    *price = ((long)(value * 100 + 0.5)) / 100.0;
    return 1;
    }
    }
    printf("Enter a valid positive price (up to Rs. %.0f).\n", MAX_PRICE);
    }
}
int readName(char name[]) {
    while (1) {
    printf("Enter Product Name: ");
    if (!readLine(name, 50)) {
    return 0;
    }
    if (name[0] != '\0' && strchr(name, '|') == NULL &&
    strspn(name, " \t") != strlen(name)) {
    return 1;
    }
    printf("Enter a name of 1-48 characters without the | symbol.\n");
    }
}
void pauseScreen() {
    char line[10];
    printf("\nPress Enter to continue...");
    readLine(line, sizeof(line));
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    printf("\n");
#endif
}
void showHeading(const char *title) {
    printf("\n============================================================\n");
    printf("%s\n", title);
    printf("============================================================\n");
}
int findProduct(int id) {
    int i;
    for (i = 0; i < count; i++) {
    if (products[i].id == id) {
    return i;
    }
    }
    return -1;
}
int saveInventory() {
    FILE *file;
    int i, ok = 1;
    file = fopen("inventory.txt", "w");
    if (file == NULL) {
    printf("Error opening inventory file for saving!\n");
    return 0;
    }
    for (i = 0; i < count; i++) {
    if (fprintf(file, "%d|%s|%.2f|%d\n",
    products[i].id, products[i].name,
    products[i].price, products[i].stock) < 0) {
    ok = 0;
    break;
    }
    }
    if (fclose(file) != 0) {
    ok = 0;
    }
    if (!ok) {
    printf("Warning: inventory could not be completely saved.\n");
    }
    return ok;
}
void loadInventory() {
    FILE *file;
    char line[200];
    struct Product item;
    file = fopen("inventory.txt", "r");
    if (file == NULL) {
    return;
    }
    count = 0;
    while (count < MAX_PRODUCTS && fgets(line, sizeof(line), file)) {
    if (sscanf(line, "%d|%49[^|]|%lf|%d",
    &item.id, item.name, &item.price, &item.stock) == 4 &&
    item.id > 0 && findProduct(item.id) == -1 &&
    item.price >= 0.01 && item.price <= MAX_PRICE &&
    item.stock >= 0 && item.stock <= MAX_STOCK) {
    products[count] = item;
    count++;
    } else {
    printf("Warning: invalid inventory record skipped.\n");
    }
    }
    fclose(file);
}
const char *stockStatus(int stock) {
    if (stock == 0) {
    return "OUT OF STOCK";
    }
    if (stock <= LOW_STOCK) {
    return "LOW STOCK";
    }
    return "Available";
}
void printTableHeader() {
    printf("%-8s %-20s %12s %8s  %s\n",
    "ID", "Product", "Price (Rs.)", "Stock", "Status");
    printf("--------------------------------------------------------------------\n");
}
void printProduct(struct Product p) {
    printf("%-8d %-20.20s %12.2f %8d  %s\n",
    p.id, p.name, p.price, p.stock, stockStatus(p.stock));
}
int selectProduct() {
    int id, index;
    if (!readInt("Enter Product ID: ", 1, INT_MAX, &id)) {
    return -1;
    }
    index = findProduct(id);
    if (index == -1) {
    printf("Product not found!\n");
    }
    return index;
}
void addProduct() {
    struct Product item;
    showHeading("ADD NEW PRODUCT");
    if (count >= MAX_PRODUCTS) {
    printf("Inventory is full!\n");
    return;
    }
    if (!readInt("Enter Product ID: ", 1, INT_MAX, &item.id)) {
    return;
    }
    if (findProduct(item.id) != -1) {
    printf("Duplicate Product ID!\n");
    return;
    }
    if (!readName(item.name) || !readPrice(&item.price)) {
    return;
    }
    if (!readInt("Enter Stock Quantity: ", 0, MAX_STOCK, &item.stock)) {
    return;
    }
    products[count] = item;
    count++;
    if (saveInventory()) {
    printf("Product added successfully!\n");
    }
}
void displayProducts() {
    int i;
    showHeading("CURRENT INVENTORY");
    if (count == 0) {
    printf("No products available!\n");
    return;
    }
    printTableHeader();
    for (i = 0; i < count; i++) {
    printProduct(products[i]);
    }
    printf("\nTotal different products: %d\n", count);
}
void searchProduct() {
    int index;
    showHeading("SEARCH PRODUCT");
    index = selectProduct();
    if (index < 0) {
    return;
    }
    printf("ID: %d\n", products[index].id);
    printf("Name: %s\n", products[index].name);
    printf("Price: Rs. %.2f\n", products[index].price);
    printf("Available Stock: %d\n", products[index].stock);
    printf("Status: %s\n", stockStatus(products[index].stock));
}
int saveSale(struct Sale sale) {
    FILE *file;
    int ok;
    file = fopen("sales.txt", "a");
    if (file == NULL) {
    printf("Error opening sales file!\n");
    return 0;
    }
    ok = fprintf(file, "%s|%d|%s|%d|%.2f\n",
    sale.date, sale.id, sale.name,
    sale.quantity, sale.total) >= 0;
    if (fclose(file) != 0) {
    ok = 0;
    }
    if (!ok) {
    printf("Error writing the sales record.\n");
    }
    return ok;
}
void printReceipt(struct Sale sale, double price, int remaining) {
    showHeading("SALES RECEIPT");
    printf("Date: %s\n", sale.date);
    printf("Product: %s\n", sale.name);
    printf("Quantity: %d\n", sale.quantity);
    printf("Unit Price: Rs. %.2f\n", price);
    printf("---------------------------------------\n");
    printf("Total Bill: Rs. %.2f\n", sale.total);
    printf("Remaining Stock: %d\n", remaining);
    printf("Thank you for shopping!\n");
}
void recordSale() {
    int index, quantity;
    time_t now;
    struct tm *local;
    struct Sale sale;
    showHeading("RECORD SALE");
    if (count == 0) {
    printf("Add products before recording a sale.\n");
    return;
    }
    displayProducts();
    index = selectProduct();
    if (index < 0) {
    return;
    }
    if (products[index].stock == 0) {
    printf("Product is out of stock!\n");
    return;
    }
    if (!readInt("Enter Quantity to Sell: ", 1, MAX_STOCK, &quantity)) {
    return;
    }
    if (quantity > products[index].stock) {
    printf("Not enough stock available!\n");
    return;
    }
    now = time(NULL);
    local = localtime(&now);
    if (local == NULL ||
    strftime(sale.date, sizeof(sale.date), "%d-%m-%Y %H:%M:%S", local) == 0) {
    strcpy(sale.date, "Unknown date");
    }
    sale.id = products[index].id;
    strcpy(sale.name, products[index].name);
    sale.quantity = quantity;
    sale.total = products[index].price * quantity;
    if (!saveSale(sale)) {
    return;
    }
    products[index].stock -= quantity;
    if (saveInventory()) {
    printf("Sale recorded successfully!\n");
    } else {
    printf("Sale saved, but inventory saving failed. Check the file.\n");
    }
    printReceipt(sale, products[index].price, products[index].stock);
    if (products[index].stock <= LOW_STOCK) {
    printf("WARNING: Product stock is low!\n");
    }
}
void lowStockAlert() {
    int i, found = 0;
    showHeading("LOW STOCK ALERT");
    printTableHeader();
    for (i = 0; i < count; i++) {
    if (products[i].stock <= LOW_STOCK) {
    printProduct(products[i]);
    found++;
    }
    }
    if (found == 0) {
    printf("No products are currently below the stock limit.\n");
    }
    printf("Products requiring restocking: %d\n", found);
}
void restockProduct() {
    int index, quantity;
    showHeading("RESTOCK PRODUCT");
    index = selectProduct();
    if (index < 0) {
    return;
    }
    if (products[index].stock == MAX_STOCK) {
    printf("Maximum stock reached!\n");
    return;
    }
    if (!readInt("Enter Quantity to Add: ", 1,
    MAX_STOCK - products[index].stock, &quantity)) {
    return;
    }
    products[index].stock += quantity;
    if (saveInventory()) {
    printf("Stock updated successfully!\n");
    }
    printProduct(products[index]);
}
int readSale(FILE *file, struct Sale *sale) {
    char line[200];
    while (fgets(line, sizeof(line), file)) {
    if (sscanf(line, "%49[^|]|%d|%49[^|]|%d|%lf",
    sale->date, &sale->id, sale->name,
    &sale->quantity, &sale->total) == 5 &&
    sale->id > 0 && sale->quantity > 0 &&
    sale->quantity <= MAX_STOCK && sale->total >= 0 &&
    sale->total <= MAX_PRICE * MAX_STOCK) {
    return 1;
    }
    }
    return 0;
}
void printSale(struct Sale sale) {
    printf("\nDate: %s\n", sale.date);
    printf("Product ID: %d\n", sale.id);
    printf("Product: %s\n", sale.name);
    printf("Quantity Sold: %d\n", sale.quantity);
    printf("Total: Rs. %.2f\n", sale.total);
    printf("---------------------------------------\n");
}
void salesHistory() {
    FILE *file;
    struct Sale sale;
    int records = 0;
    showHeading("SALES HISTORY");
    file = fopen("sales.txt", "r");
    if (file == NULL) {
    printf("No sales recorded yet!\n");
    return;
    }
    while (readSale(file, &sale)) {
    printSale(sale);
    records++;
    }
    fclose(file);
    printf("\nTotal sales records: %d\n", records);
}
void calculateSalesReport(int filterId, const char *filterDate) {
    FILE *file;
    struct Sale sale;
    int transactions = 0;
    double itemsSold = 0, revenue = 0;
    file = fopen("sales.txt", "r");
    if (file == NULL) {
    printf("No sales recorded yet!\n");
    return;
    }
    while (readSale(file, &sale)) {
    if (filterId != 0 && sale.id != filterId) {
    continue;
    }
    if (filterDate != NULL && strncmp(sale.date, filterDate, 10) != 0) {
    continue;
    }
    revenue += sale.total;
    itemsSold += sale.quantity;
    transactions++;
    }
    fclose(file);
    printf("Total Transactions: %d\n", transactions);
    printf("Total Items Sold: %.0f\n", itemsSold);
    printf("Total Revenue: Rs. %.2f\n", revenue);
    if (transactions > 0) {
    printf("Average Sale: Rs. %.2f\n", revenue / transactions);
    }
}
void salesReport() {
    showHeading("SALES REPORT");
    calculateSalesReport(0, NULL);
}
void editProduct() {
    int index, option;
    char newName[50];
    double newPrice;
    showHeading("EDIT PRODUCT");
    index = selectProduct();
    if (index < 0) {
    return;
    }
    printProduct(products[index]);
    printf("1. Change Product Name\n");
    printf("2. Change Product Price\n");
    printf("3. Cancel\n");
    if (!readInt("Choose an option: ", 1, 3, &option)) {
    return;
    }
    if (option == 1) {
    if (!readName(newName)) {
    return;
    }
    strcpy(products[index].name, newName);
    } else if (option == 2) {
    if (!readPrice(&newPrice)) {
    return;
    }
    products[index].price = newPrice;
    } else {
    return;
    }
    if (saveInventory()) {
    printf("Product updated successfully!\n");
    }
    printf("Previous sales records remain unchanged.\n");
}
int containsName(const char *name, const char *keyword) {
    int i, j;
    for (i = 0; name[i] != '\0'; i++) {
    j = 0;
    while (keyword[j] != '\0' && name[i + j] != '\0' &&
    tolower((unsigned char)name[i + j]) ==
    tolower((unsigned char)keyword[j])) {
    j++;
    }
    if (keyword[j] == '\0') {
    return 1;
    }
    }
    return 0;
}
void searchByName() {
    int i, found = 0;
    char keyword[50];
    showHeading("SEARCH PRODUCT BY NAME");
    printf("Enter part of the product name: ");
    if (!readLine(keyword, sizeof(keyword)) || keyword[0] == '\0') {
    return;
    }
    printTableHeader();
    for (i = 0; i < count; i++) {
    if (containsName(products[i].name, keyword)) {
    printProduct(products[i]);
    found++;
    }
    }
    printf("Matching products: %d\n", found);
}

void sortedInventory() {
    struct Product copy[MAX_PRODUCTS], temp;
    int i, j, option, swap;
    showHeading("SORT INVENTORY");
    printf("1. Name (A-Z)\n");
    printf("2. Price (Low to High)\n");
    printf("3. Stock (Low to High)\n");
    if (!readInt("Select sorting method: ", 1, 3, &option)) {
    return;
    }
    for (i = 0; i < count; i++) {
    copy[i] = products[i];
    }
    for (i = 0; i < count - 1; i++) {
    for (j = i + 1; j < count; j++) {
    swap = 0;
    if (option == 1 && strcmp(copy[i].name, copy[j].name) > 0) {
    swap = 1;
    } else if (option == 2 && copy[i].price > copy[j].price) {
    swap = 1;
    } else if (option == 3 && copy[i].stock > copy[j].stock) {
    swap = 1;
    }
    if (swap) {
    temp = copy[i];
    copy[i] = copy[j];
    copy[j] = temp;
    }
    }
    }
    printTableHeader();
    for (i = 0; i < count; i++) {
    printProduct(copy[i]);
    }
}
void inventorySummary() {
    int i, low = 0, empty = 0;
    double totalUnits = 0, stockValue = 0;
    showHeading("INVENTORY SUMMARY");
    for (i = 0; i < count; i++) {
    totalUnits += products[i].stock;
    stockValue += products[i].price * products[i].stock;
    if (products[i].stock == 0) {
    empty++;
    } else if (products[i].stock <= LOW_STOCK) {
    low++;
    }
    }
    printf("Different Products: %d\n", count);
    printf("Total Units in Stock: %.0f\n", totalUnits);
    printf("Low Stock Products: %d\n", low);
    printf("Out of Stock Products: %d\n", empty);
    printf("Estimated Retail Stock Value: Rs. %.2f\n", stockValue);
}
void productSalesReport() {
    int id;
    showHeading("PRODUCT SALES REPORT");
    if (readInt("Enter Product ID: ", 1, INT_MAX, &id)) {
    calculateSalesReport(id, NULL);
    }
}
void dailySalesReport() {
    time_t now;
    struct tm *local;
    char today[11];
    showHeading("TODAY'S SALES REPORT");
    now = time(NULL);
    local = localtime(&now);
    if (local == NULL || strftime(today, sizeof(today), "%d-%m-%Y", local) == 0) {
    printf("Could not read the system date.\n");
    return;
    }
    printf("Date: %s\n", today);
    calculateSalesReport(0, today);
}
void showHelp() {
    showHeading("MINI SHOP HELP");
    printf("Add a product using a unique positive ID.\n");
    printf("Choose Record Sale to deduct stock and print a receipt.\n");
    printf("Use Restock Product when new stock arrives.\n");
    printf("Stock of %d or fewer units triggers an alert.\n", LOW_STOCK);
    printf("Use the reports to view revenue and inventory value.\n");
    printf("Data is stored in inventory.txt and sales.txt.\n");
    printf("Run from the same working folder to load your previous data.\n");
    printf("Keep backup copies of these files to protect your records.\n");
}
void adjustStock() {
    int index, newStock, confirm, oldStock;
    showHeading("STOCK COUNT ADJUSTMENT");
    index = selectProduct();
    if (index < 0) {
    return;
    }
    oldStock = products[index].stock;
    printf("Current Recorded Stock: %d\n", oldStock);
    if (!readInt("Enter Actual Count: ", 0, MAX_STOCK, &newStock)) {
    return;
    }
    printf("Stock Difference: %+d\n", newStock - oldStock);
    if (!readInt("Confirm adjustment (1=Yes, 0=No): ", 0, 1, &confirm)) {
    return;
    }
    if (!confirm) {
    printf("Adjustment cancelled.\n");
    return;
    }
    products[index].stock = newStock;
    if (saveInventory()) {
    printf("Stock count corrected successfully.\n");
    }
    printf("This correction does not create a sale.\n");
}
int monthDays(int month, int year) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30,
    31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
    return 0;
    }
    if (month == 2 &&
    (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) {
    return 29;
    }
    return daysInMonth[month - 1];
}
int readDate(char date[]) {
    int day, month, year, i, valid;
    while (1) {
    printf("Enter date (DD-MM-YYYY): ");
    if (!readLine(date, 30)) {
    return 0;
    }
    valid = strlen(date) == 10;
    if (valid) {
    for (i = 0; i < 10; i++) {
    if ((i == 2 || i == 5) ? date[i] != '-' :
    !isdigit((unsigned char)date[i])) {
    valid = 0;
    }
    }
    }
    if (valid && sscanf(date, "%d-%d-%d", &day, &month, &year) == 3 &&
    year >= 1 && day >= 1 && day <= monthDays(month, year)) {
    return 1;
    }
    printf("Invalid date. Please try again.\n");
    }
}
void searchSalesByDate() {
    char date[30];
    FILE *file;
    struct Sale sale;
    int found = 0;
    showHeading("SEARCH SALES BY DATE");
    if (!readDate(date)) {
    return;
    }
    file = fopen("sales.txt", "r");
    if (file == NULL) {
    printf("No sales recorded yet!\n");
    return;
    }
    while (readSale(file, &sale)) {
    if (strncmp(sale.date, date, 10) == 0) {
    printSale(sale);
    found++;
    }
    }
    fclose(file);
    printf("Matching Sales: %d\n", found);
    if (found > 0) {
    calculateSalesReport(0, date);
    }
}
void bestSellingProducts() {
    FILE *file;
    struct Sale sale;
    double units[MAX_PRODUCTS] = {0};
    double revenue[MAX_PRODUCTS] = {0};
    int order[MAX_PRODUCTS], i, j, index, temp, shown = 0;
    showHeading("BEST SELLING PRODUCTS");
    file = fopen("sales.txt", "r");
    if (file == NULL) {
    printf("No sales recorded yet!\n");
    return;
    }
    while (readSale(file, &sale)) {
    index = findProduct(sale.id);
    if (index >= 0) {
    units[index] += sale.quantity;
    revenue[index] += sale.total;
    }
    }
    fclose(file);
    for (i = 0; i < count; i++) {
    order[i] = i;
    }
    for (i = 0; i < count - 1; i++) {
    for (j = i + 1; j < count; j++) {
    if (units[order[j]] > units[order[i]]) {
    temp = order[i];
    order[i] = order[j];
    order[j] = temp;
    }
    }
    }
    printf("%-6s %-20s %12s %15s\n", "Rank", "Name", "Units Sold", "Revenue");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
    index = order[i];
    if (units[index] > 0) {
    shown++;
    printf("%-6d %-20.20s %12.0f %15.2f\n",
    shown, products[index].name, units[index], revenue[index]);
    }
    }
    if (!shown) {
    printf("No recorded sales for current products.\n");
    }
}
void reorderList() {
    int target, i, quantity, productsNeeded = 0;
    double unitsNeeded = 0;
    showHeading("STOCK REORDER PLANNER");
    if (!readInt("Enter desired stock level: ", LOW_STOCK + 1,
    MAX_STOCK, &target)) {
    return;
    }
    printf("%-8s %-20s %10s %12s\n", "ID", "Product", "Stock", "Order Qty");
    for (i = 0; i < count; i++) {
    if (products[i].stock <= LOW_STOCK) {
    quantity = target - products[i].stock;
    printf("%-8d %-20.20s %10d %12d\n",
    products[i].id, products[i].name, products[i].stock, quantity);
    unitsNeeded += quantity;
    productsNeeded++;
    }
    }
    printf("Products to order: %d\n", productsNeeded);
    printf("Total units required: %.0f\n", unitsNeeded);
    if (!productsNeeded) {
    printf("No low-stock products require reordering.\n");
    }
    printf("This report does not change inventory.\n");
}
void exportInventoryReport() {
    FILE *file;
    int i, ok = 1;
    double totalValue = 0;
    showHeading("EXPORT INVENTORY REPORT");
    file = fopen("inventory_report.txt", "w");
    if (file == NULL) {
    printf("Unable to create report.\n");
    return;
    }
    if (fprintf(file, "MINI SHOP - INVENTORY REPORT\n\n") < 0) {
    ok = 0;
    }
    for (i = 0; i < count; i++) {
    totalValue += products[i].price * products[i].stock;
    if (fprintf(file, "%d | %s | Rs. %.2f | Qty: %d | %s\n",
    products[i].id, products[i].name, products[i].price,
    products[i].stock, stockStatus(products[i].stock)) < 0) {
    ok = 0;
    }
    }
    if (fprintf(file, "\nProduct count: %d\nRetail stock value: Rs. %.2f\n",
    count, totalValue) < 0) {
    ok = 0;
    }
    if (fclose(file) != 0) {
    ok = 0;
    }
    if (ok) {
    printf("Report saved to inventory_report.txt\n");
    } else {
    printf("Report could not be completely saved.\n");
    }
}
int backupFile(const char *source, const char *destination) {
    FILE *input, *output;
    int ch, ok = 1;
    input = fopen(source, "rb");
    if (input == NULL) {
    printf("Cannot open %s. No backup created.\n", source);
    return 0;
    }
    output = fopen(destination, "wb");
    if (output == NULL) {
    fclose(input);
    printf("Cannot create %s.\n", destination);
    return 0;
    }
    while ((ch = fgetc(input)) != EOF) {
    if (fputc(ch, output) == EOF) {
    ok = 0;
    break;
        }
    }
    if (ferror(input)) {
    ok = 0;
    }
    fclose(input);
    if (fclose(output) != 0) {
    ok = 0;
    }
    if (ok) {
    printf("Created backup: %s\n", destination);
    } else {
    printf("Backup incomplete: %s\n", destination);
    }
    return ok;
}
void backupData() {
    int confirm;
    showHeading("BACKUP SHOP DATA");
    printf("Existing backup files with the same names will be replaced.\n");
    if (!readInt("Continue (1=Yes, 0=No): ", 0, 1, &confirm) || !confirm) {
    return;
    }
    if (saveInventory()) {
   backupFile("inventory.txt", "inventory_backup.txt");
    }
    backupFile("sales.txt", "sales_backup.txt");
}
void showMenu() {
    showHeading("MINI SHOP INVENTORY & SALES TRACKER");
    printf(" 1. Add New Product\n");
    printf(" 2. Display Inventory\n");
    printf(" 3. Search Product by ID\n");
    printf(" 4. Record Sale\n");
    printf(" 5. Low Stock Alert\n");
    printf(" 6. Restock Product\n");
    printf(" 7. Sales History\n");
    printf(" 8. Sales Report\n");
    printf("9. Edit Product\n");
    printf("10. Search Product by Name\n");
    printf("11. Sort Inventory\n");
    printf("12. Inventory Summary\n");
    printf("13. Product Sales Report\n");
    printf("14. Today's Sales Report\n");
    printf("15. Help\n");
    printf("16. Adjust Stock Count\n");
    printf("17. Search Sales by Date\n");
    printf("18. Best Selling Products\n");
    printf("19. Stock Reorder Planner\n");
    printf("20. Export Inventory Report\n");
    printf("22. Backup Shop Data\n");
    printf("22.Exit\n")
    printf("============================================================\n");
}
int main() {
    int choice = 0;
    loadInventory();
    do {
clearScreen();
showMenu();
if (!readInt("Enter your choice: ", 1, 22, &choice)) {
break;
}
switch (choice) {
case 1: addProduct(); break;
case 2: displayProducts(); break;
case 3: searchProduct(); break;
case 4: recordSale(); break;
case 5: lowStockAlert(); break;
case 6: restockProduct(); break;
case 7: salesHistory(); break;
case 8: salesReport(); break;
case 9:
if (saveInventory()) {
 printf("Inventory saved successfully.\n");
}
printf("Thank you for using Mini Shop!\n");
break;
case 10: editProduct(); break;
case 11: searchByName(); break;
case 12: sortedInventory(); break;
case 13: inventorySummary(); break;
case 14: productSalesReport(); break;
case 15: dailySalesReport(); break;
case 17: adjustStock(); break;
case 18: searchSalesByDate(); break;
case 19: bestSellingProducts(); break;
case 20: reorderList(); break;
case 21: exportInventoryReport(); break;
case 22: backupData(); break;
}
if (choice != 9) {
pauseScreen();
}
    } while (choice != 9);
    return 0;
}
