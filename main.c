#include <stdio.h>
#include <string.h>
// Date structure for storing day, month, year
typedef struct {
int day;
int month;
int year;
} Date;
// Enum for account types - only one type per customer
typedef enum {
REGULAR = 0,
RETIRED = 1,
MORTGAGE = 2
} AccountType;
// Customer structure containing personal and bank information
typedef struct {
int customerID; // Index of customer in array
char fullName[100]; // Customer's full name
Date dateOfBirth; // Date of birth (day/month/year)
AccountType accountType; // Flag: REGULAR, RETIRED, or MORTGAGE
double balance; // Current bank balance
// RETIRED: balance = retirement account
// MORTGAGE: balance = negative (debt)
} Customer;
// Function pointer type for deposit and withdraw operations
typedef void (*TransactionFunc)(Customer*, double);
// Regular account deposit function
void depositRegular(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
c->balance += amount;
printf("Deposited %f to %s.\n", amount, c->fullName);
}
// Regular account withdraw function
void withdrawRegular(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
if (c->balance < amount) {
printf("Insufficient funds.\n");
return;
}
c->balance -= amount;
printf("Withdrew %f from %s.\n", amount, c->fullName);
}
// Retirement account deposit function
void depositRetirement(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
c->balance += amount;
printf("Deposited %f to %s.\n", amount, c->fullName);
}
// Retirement account withdraw function
void withdrawRetirement(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
if (c->balance < amount) {
printf("Insufficient funds.\n");
return;
}
c->balance -= amount;
printf("Withdrew %f from %s.\n", amount, c->fullName);
}
// Mortgage account deposit (payment reduces debt)
void depositMortgage(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
c->balance += amount; // Reduces debt (moves toward 0)



if (c->balance > 0) {
c->balance = 0; // Cannot overpay mortgage
}
printf("Deposited %f to %s.\n", amount, c->fullName);
}
// Mortgage account withdraw (borrowing increases debt)
void withdrawMortgage(Customer *c, double amount) {
if (amount <= 0) {
printf("Invalid amount.\n");
return;
}
c->balance -= amount; // Increases debt (more negative)
printf("Withdrew %f from %s.\n", amount, c->fullName);
}
// Display customer information using pointer parameter
void displayCustomer(Customer *customer) {
// Use arrow operator to access members via pointer
printf("Name: %s\n", customer->fullName);
printf("DOB: %02d/%02d/%d\n", customer->dateOfBirth.day, 
customer->dateOfBirth.month, customer->dateOfBirth.year);
printf("Balance: %.2f\n", customer->balance);
// Display account-specific information
switch(customer->accountType) {
case RETIRED:
printf("Retirement balance: %.2f\n", customer->balance);
break;
case MORTGAGE:
printf("Mortgage debt: %.2f\n", -(customer->balance)); // Show debt as positive
break;
default:
break;
}
}
int main() {
// Initialize customers with hardcoded data
// customerID is simply the array index
Customer customers[] = {
{0, "Ada Lovelace", {10, 12, 1815}, RETIRED, 5000.00}, // Retirement account
{1, "John Von Neumann", {28, 12, 1903}, MORTGAGE, -200000.00}, // Mortgage debt (negative)
{2, "Alan Turing", {23, 6, 1912}, REGULAR, 10000.00} // Regular account
};
// Function pointer arrays - avoids long if-else chains
// Each index corresponds to AccountType enum value
TransactionFunc depositFunctions[] = {
depositRegular, // [0] REGULAR
depositRetirement, // [1] RETIRED
depositMortgage // [2] MORTGAGE
};
TransactionFunc withdrawFunctions[] = {
withdrawRegular, // [0] REGULAR
withdrawRetirement, // [1] RETIRED
withdrawMortgage // [2] MORTGAGE
};
int numCustomers = sizeof(customers) / sizeof(Customer);
int choice, id;
double amount;
// Main menu loop
while (1) {
printf("MENU\n");
printf("1. Deposit\n");
printf("2. Withdraw\n");
printf("3. Print customer\n");
printf("0. Exit\n");
printf("Choice: ");
scanf("%d", &choice);
if (choice == 0) {
break;
}
if (choice == 1 || choice == 2) {
printf("ID: ");
scanf("%d", &id);
if (id < 0 || id >= 3) {
printf("Invalid ID.\n");
continue;
}



printf("Amount: ");
scanf("%lf", &amount);
DepositFunc depositFunc;
WithdrawFunc withdrawFunc;
if (customers[id].isRetired) {
depositFunc = depositRetirement;
withdrawFunc = withdrawRetirement;
} else if (customers[id].hasMortgage) {
depositFunc = depositMortgage;
withdrawFunc = withdrawMortgage;
} else {
depositFunc = depositRegular;
withdrawFunc = withdrawRegular;
}
if (choice == 1) {
depositFunc(&customers[id], amount);
} else {
withdrawFunc(&customers[id], amount);
}
} else if (choice == 3) {
printf("ID: ");
scanf("%d", &id);
if (id < 0 || id >= 3) {
printf("Invalid ID.\n");
continue;
}
displayCustomer(&customers[id]);
}
}
return 0;
