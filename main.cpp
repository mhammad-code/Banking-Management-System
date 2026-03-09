#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct BankAccount {
    string name;
    int accountNumber;
    double balance;
};

const int MAX_ACCOUNTS = 100;
BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;

// Function declarations
void mainMenu();
void createAccount();
void deposit();
void withdraw();
void displayAccount();
int findAccountIndex(int accountNumber);
bool isAccountNumberUnique(int accountNumber);
void loadAccountsFromFile();
void saveAccountsToFile();
int getValidatedInt(string prompt);
double getValidatedDouble(string prompt);

int main() {
    loadAccountsFromFile();
    mainMenu();
    saveAccountsToFile();
    return 0;
}

void mainMenu() {
    int choice;
    do {
        cout << "\n=== Banking System Menu ===\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. View Account Details\n";
        cout << "5. Exit\n";
        choice = getValidatedInt("Enter your choice (1-5): ");

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: displayAccount(); break;
            case 5: cout << "Thank you for using the banking system.\n"; break;
            default: cout << "Invalid choice. Please enter a number from 1 to 5.\n";
        }
    } while (choice != 5);
}

void createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        cout << "Account limit reached. Cannot create more accounts.\n";
        return;
    }

    BankAccount acc;
    cout << "Enter account holder's name: ";
    cin.ignore();
    getline(cin, acc.name);

    do {
        acc.accountNumber = getValidatedInt("Enter a unique account number: ");
        if (!isAccountNumberUnique(acc.accountNumber)) {
            cout << "This account number already exists. Try another.\n";
        }
    } while (!isAccountNumberUnique(acc.accountNumber));

    acc.balance = getValidatedDouble("Enter initial deposit amount: ");
    accounts[accountCount++] = acc;
    cout << "Account created successfully.\n";
    saveAccountsToFile();
}

void deposit() {
    int accNo = getValidatedInt("Enter account number: ");
    int index = findAccountIndex(accNo);

    if (index != -1) {
        double amount = getValidatedDouble("Enter amount to deposit: ");
        accounts[index].balance += amount;
        cout << "Deposit successful. New balance: " << accounts[index].balance << "\n";
        saveAccountsToFile();
    } else {
        cout << "Account not found.\n";
    }
}

void withdraw() {
    int accNo = getValidatedInt("Enter account number: ");
    int index = findAccountIndex(accNo);

    if (index != -1) {
        double amount = getValidatedDouble("Enter amount to withdraw: ");
        if (amount <= accounts[index].balance) {
            accounts[index].balance -= amount;
            cout << "Withdrawal successful. Remaining balance: " << accounts[index].balance << "\n";
            saveAccountsToFile();
        } else {
            cout << "Insufficient balance.\n";
        }
    } else {
        cout << "Account not found.\n";
    }
}

void displayAccount() {
    int accNo = getValidatedInt("Enter account number: ");
    int index = findAccountIndex(accNo);

    if (index != -1) {
        cout << "Account holder: " << accounts[index].name << "\n";
        cout << "Account number: " << accounts[index].accountNumber << "\n";
        cout << "Balance: " << accounts[index].balance << "\n";
    } else {
        cout << "Account not found.\n";
    }
}

int findAccountIndex(int accountNumber) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber)
            return i;
    }
    return -1;
}

bool isAccountNumberUnique(int accountNumber) {
    return findAccountIndex(accountNumber) == -1;
}

void saveAccountsToFile() {
    ofstream file("accounts.txt");
    for (int i = 0; i < accountCount; i++) {
        file << accounts[i].name << "\n";
        file << accounts[i].accountNumber << "\n";
        file << accounts[i].balance << "\n";
    }
    file.close();
}

void loadAccountsFromFile() {
    ifstream file("accounts.txt");
    if (!file.is_open()) return;

    while (getline(file, accounts[accountCount].name)) {
        file >> accounts[accountCount].accountNumber;
        file >> accounts[accountCount].balance;
        file.ignore(); // Ignore the leftover newline
        accountCount++;
        if (accountCount >= MAX_ACCOUNTS) break;
    }
    file.close();
}

int getValidatedInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail()) {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a valid integer.\n";
    }
}

double getValidatedDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= 0) {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a valid amount (non-negative number).\n";
    }
}