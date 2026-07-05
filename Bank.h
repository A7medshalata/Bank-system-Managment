#ifndef BANK_H
#define BANK_H

#include <string>
#include <map>
#include "Customer.h"
#include "Account.h"
#include "Employee.h"
using namespace std;

enum LoginResult { LOGIN_FAILED, LOGIN_EMPLOYEE, LOGIN_CUSTOMER };

class Bank {
private:
    map<string, Customer> customers;
    map<string, Account> accounts;
    map<string, Employee> employees;
    int nextCustomerId;
    int nextAccountNumber;

    
    const string CUSTOMERS_FILE = "customers.txt";
    const string ACCOUNTS_FILE = "accounts.txt";
    const string TRANSACTIONS_FILE = "transactions.txt";
    const string EMPLOYEES_FILE = "employees.txt";
    const string COUNTERS_FILE = "counters.txt";

    void loadCustomers();
    void loadAccounts();
    void loadTransactions();
    void loadEmployees();
    void loadCounters();

    void saveCustomers();
    void saveAccounts();
    void saveEmployees();
    void saveCounters();
    void appendTransaction(string accNum, string type, double amount, double balanceAfter, string dateTime);

public:
    Bank();
    void loadAllData();

    
    LoginResult login(string username, string password, Customer** outCustomer, Employee** outEmployee);


    string createCustomer(string name, string password);
    string createAccount(string customerId, double initialDeposit);
    void displayAllCustomers() const;
    void displayAllAccounts() const;

    
    bool deposit(string accNum, double amount);
    bool withdraw(string accNum, double amount);
    bool transfer(string fromAcc, string toAcc, double amount);

    Account* findAccount(string accNum);
    Customer* findCustomer(string custId);
    bool accountBelongsToCustomer(string accNum, string custId);

    void showAccountDetails(string accNum);
    void showTransactionHistory(string accNum, int count = 5);
};

#endif