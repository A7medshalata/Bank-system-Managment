#include <iostream>
#include "Bank.h"
#include "Account.h"
#include "Customer.h"
#include "Employee.h"       
#include "Transaction.h"
#include "Bank.cpp"
#include "Account.cpp"
#include "Customer.cpp"
#include "Employee.cpp"
#include "Transaction.cpp"


using namespace std;

void employeeMenu(Bank& bank);
void customerMenu(Bank& bank, Customer* cust);

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n===== Bank Login =====\n";
        cout << "1. Login\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            string username, password;
            cout << "Username / Customer ID: "; cin >> username;
            cout << "Password: "; cin >> password;

            Customer* cust = nullptr;
            Employee* emp = nullptr;
            LoginResult result = bank.login(username, password, &cust, &emp);

            if (result == LOGIN_EMPLOYEE) {
                cout << "Welcome, Employee!\n";
                employeeMenu(bank);
            }
            else if (result == LOGIN_CUSTOMER) {
                cout << "Welcome, " << cust->getName() << "!\n";
                customerMenu(bank, cust);
            }
            else {
                cout << "Invalid username or password.\n";
            }
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}


void employeeMenu(Bank& bank) {
    int choice;
    do {
        cout << "\n----- Employee Menu -----\n";
        cout << "1. Create New Customer\n";
        cout << "2. Create New Account\n";
        cout << "3. Show All Customers\n";
        cout << "4. Show All Accounts\n";
        cout << "5. Deposit to Any Account\n";
        cout << "6. Withdraw from Any Account\n";
        cout << "7. Transfer Between Accounts\n";
        cout << "8. Show Account Transaction History\n";
        cout << "0. Logout\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            string name, pass;
            cout << "Customer Name: "; cin.ignore(); getline(cin, name);
            cout << "Set Password: "; cin >> pass;
            string id = bank.createCustomer(name, pass);
            cout << "Customer created. ID = " << id << " (use this as username in login)\n";
        }
        else if (choice == 2) {
            string custId; double initial;
            cout << "Customer ID: "; cin >> custId;
            cout << "Initial Deposit: "; cin >> initial;
            string acc = bank.createAccount(custId, initial);
            if (acc.empty()) cout << "Customer not found.\n";
            else cout << "Account created. Number = " << acc << endl;
        }
        else if (choice == 3) bank.displayAllCustomers();
        else if (choice == 4) bank.displayAllAccounts();
        else if (choice == 5) {
            string acc; double amount;
            cout << "Account Number: "; cin >> acc;
            cout << "Amount: "; cin >> amount;
            cout << (bank.deposit(acc, amount) ? "Deposit done.\n" : "Failed.\n");
        }
        else if (choice == 6) {
            string acc; double amount;
            cout << "Account Number: "; cin >> acc;
            cout << "Amount: "; cin >> amount;
            cout << (bank.withdraw(acc, amount) ? "Withdraw done.\n" : "Failed.\n");
        }
        else if (choice == 7) {
            string from, to; double amount;
            cout << "From Account: "; cin >> from;
            cout << "To Account: "; cin >> to;
            cout << "Amount: "; cin >> amount;
            cout << (bank.transfer(from, to, amount) ? "Transfer done.\n" : "Failed.\n");
        }
        else if (choice == 8) {
            string acc;
            cout << "Account Number: "; cin >> acc;
            bank.showTransactionHistory(acc, 10);
        }

    } while (choice != 0);
}


void customerMenu(Bank& bank, Customer* cust) {
    int choice;
    do {
        cout << "\n----- Customer Menu (" << cust->getName() << ") -----\n";
        cout << "1. Show My Accounts\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer to Another Account\n";
        cout << "5. Show Transaction History\n";
        cout << "0. Logout\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            for (auto& accNum : cust->getAccountNumbers())
                bank.showAccountDetails(accNum);
        }
        else if (choice == 2) {
            string acc; double amount;
            cout << "Your Account Number: "; cin >> acc;
            if (!bank.accountBelongsToCustomer(acc, cust->getId())) {
                cout << "This account does not belong to you.\n";
                continue;
            }
            cout << "Amount: "; cin >> amount;
            cout << (bank.deposit(acc, amount) ? "Deposit done.\n" : "Failed.\n");
        }
        else if (choice == 3) {
            string acc; double amount;
            cout << "Your Account Number: "; cin >> acc;
            if (!bank.accountBelongsToCustomer(acc, cust->getId())) {
                cout << "This account does not belong to you.\n";
                continue;
            }
            cout << "Amount: "; cin >> amount;
            cout << (bank.withdraw(acc, amount) ? "Withdraw done.\n" : "Failed (insufficient balance).\n");
        }
        else if (choice == 4) {
            string from, to; double amount;
            cout << "Your Account Number: "; cin >> from;
            if (!bank.accountBelongsToCustomer(from, cust->getId())) {
                cout << "This account does not belong to you.\n";
                continue;
            }
            cout << "To Account: "; cin >> to;
            cout << "Amount: "; cin >> amount;
            cout << (bank.transfer(from, to, amount) ? "Transfer done.\n" : "Failed.\n");
        }
        else if (choice == 5) {
            string acc;
            cout << "Your Account Number: "; cin >> acc;
            if (!bank.accountBelongsToCustomer(acc, cust->getId())) {
                cout << "This account does not belong to you.\n";
                continue;
            }
            bank.showTransactionHistory(acc, 10);
        }

    } while (choice != 0);
}