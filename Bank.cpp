#include "Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

Bank::Bank() {
    nextCustomerId = 1000;
    nextAccountNumber = 5000;
    loadAllData();

    // لو مفيش موظفين خالص (أول مرة يشتغل البرنامج) نعمل حساب أدمن افتراضي
    if (employees.empty()) {
        employees["admin"] = Employee("admin", "admin123", "Bank Manager");
        saveEmployees();
    }
}

void Bank::loadAllData() {
    loadEmployees();
    loadCustomers();
    loadAccounts();
    loadTransactions();
    loadCounters();
}

// ================= تحميل البيانات =================
void Bank::loadCustomers() {
    ifstream file(CUSTOMERS_FILE);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, name, pass;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, pass, '|');
        customers[id] = Customer(id, name, pass);
    }
}

void Bank::loadAccounts() {
    ifstream file(ACCOUNTS_FILE);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string accNum, ownerId, ownerName, balanceStr;
        getline(ss, accNum, '|');
        getline(ss, ownerId, '|');
        getline(ss, ownerName, '|');
        getline(ss, balanceStr, '|');
        double balance = stod(balanceStr);
        accounts[accNum] = Account(accNum, ownerId, ownerName, balance, false); // isNew=false عشان ميعملش ترانزاكشن جديدة
        if (customers.find(ownerId) != customers.end())
            customers[ownerId].addAccountNumber(accNum);
    }
}

void Bank::loadTransactions() {
    ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string accNum, type, amountStr, balanceStr, dateTime;
        getline(ss, accNum, '|');
        getline(ss, type, '|');
        getline(ss, amountStr, '|');
        getline(ss, balanceStr, '|');
        getline(ss, dateTime, '|');
        if (accounts.find(accNum) != accounts.end())
            accounts[accNum].loadTransactionRecord(type, stod(amountStr), stod(balanceStr), dateTime);
    }
}

void Bank::loadEmployees() {
    ifstream file(EMPLOYEES_FILE);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string username, password, name;
        getline(ss, username, '|');
        getline(ss, password, '|');
        getline(ss, name, '|');
        employees[username] = Employee(username, password, name);
    }
}

void Bank::loadCounters() {
    ifstream file(COUNTERS_FILE);
    if (!file.is_open()) return;
    file >> nextCustomerId >> nextAccountNumber;
}

// ================= حفظ البيانات =================
void Bank::saveCustomers() {
    ofstream file(CUSTOMERS_FILE);
    for (auto& pair : customers)
        file << pair.second.getId() << "|" << pair.second.getName() << "|" << pair.second.getPassword() << "\n";
}

void Bank::saveAccounts() {
    ofstream file(ACCOUNTS_FILE);
    for (auto& pair : accounts)
        file << pair.second.getAccountNumber() << "|" << pair.second.getOwnerId() << "|"
             << pair.second.getOwnerName() << "|" << pair.second.getBalance() << "\n";
}

void Bank::saveEmployees() {
    ofstream file(EMPLOYEES_FILE);
    for (auto& pair : employees)
        file << pair.second.getUsername() << "|" << pair.second.getPassword() << "|" << pair.second.getName() << "\n";
}

void Bank::saveCounters() {
    ofstream file(COUNTERS_FILE);
    file << nextCustomerId << " " << nextAccountNumber;
}

void Bank::appendTransaction(string accNum, string type, double amount, double balanceAfter, string dateTime) {
    ofstream file(TRANSACTIONS_FILE, ios::app); // append وليس overwrite
    file << accNum << "|" << type << "|" << amount << "|" << balanceAfter << "|" << dateTime << "\n";
}

// ================= تسجيل الدخول الموحد =================
LoginResult Bank::login(string username, string password, Customer** outCustomer, Employee** outEmployee) {
    // 1) نجرب كموظف الأول
    auto empIt = employees.find(username);
    if (empIt != employees.end() && empIt->second.checkPassword(password)) {
        *outEmployee = &(empIt->second);
        return LOGIN_EMPLOYEE;
    }

    // 2) نجرب كعميل (الـ username هنا هو الـ Customer ID)
    auto custIt = customers.find(username);
    if (custIt != customers.end() && custIt->second.checkPassword(password)) {
        *outCustomer = &(custIt->second);
        return LOGIN_CUSTOMER;
    }

    return LOGIN_FAILED;
}

// ================= صلاحيات الموظف =================
string Bank::createCustomer(string name, string password) {
    string id = "C" + to_string(nextCustomerId++);
    customers[id] = Customer(id, name, password);
    saveCustomers();
    saveCounters();
    return id;
}

string Bank::createAccount(string customerId, double initialDeposit) {
    if (customers.find(customerId) == customers.end()) return "";

    string accNum = "A" + to_string(nextAccountNumber++);
    accounts[accNum] = Account(accNum, customerId, customers[customerId].getName(), initialDeposit, true);
    customers[customerId].addAccountNumber(accNum);

    saveAccounts();
    saveCounters();
    if (initialDeposit > 0) {
        // نسجل عملية الإيداع الابتدائي في ملف الترانزاكشنز كمان
        auto& hist = accounts[accNum].getHistory();
        appendTransaction(accNum, hist.back().getType(), hist.back().getamount(), hist.back().getbalanceafter(), hist.back().getdatatime());
    }
    return accNum;
}

void Bank::displayAllCustomers() const {
    cout << "===== All Customers =====\n";
    for (auto& pair : customers) {
        cout << "ID: " << pair.second.getId() << " | Name: " << pair.second.getName() << " | Accounts: ";
        for (auto& acc : pair.second.getAccountNumbers()) cout << acc << " ";
        cout << endl;
    }
}

void Bank::displayAllAccounts() const {
    cout << "===== All Accounts =====\n";
    for (auto& pair : accounts) pair.second.ShowAccountInfo();
}

// ================= عمليات عامة =================
Account* Bank::findAccount(string accNum) {
    auto it = accounts.find(accNum);
    return (it != accounts.end()) ? &(it->second) : nullptr;
}

Customer* Bank::findCustomer(string custId) {
    auto it = customers.find(custId);
    return (it != customers.end()) ? &(it->second) : nullptr;
}

bool Bank::accountBelongsToCustomer(string accNum, string custId) {
    Account* acc = findAccount(accNum);
    return acc && acc->getOwnerId() == custId;
}

bool Bank::deposit(string accNum, double amount) {
    Account* acc = findAccount(accNum);
    if (!acc || amount <= 0) return false;
    acc->deposit(amount);
    saveAccounts();
    auto& hist = acc->getHistory();
    appendTransaction(accNum, hist.back().getType(), hist.back().getamount(), hist.back().getbalanceafter(), hist.back().getdatatime());
    return true;
}

bool Bank::withdraw(string accNum, double amount) {
    Account* acc = findAccount(accNum);
    if (!acc || amount <= 0) return false;
    if (!acc->Withdraw(amount)) return false;
    saveAccounts();
    auto& hist = acc->getHistory();
    appendTransaction(accNum, hist.back().getType(), hist.back().getamount(), hist.back().getbalanceafter(), hist.back().getdatatime());
    return true;
}

bool Bank::transfer(string fromAcc, string toAcc, double amount) {
    Account* from = findAccount(fromAcc);
    Account* to = findAccount(toAcc);
    if (!from || !to || amount <= 0) return false;
    if (!from->Withdraw(amount)) return false;
    to->deposit(amount);

    saveAccounts();
    auto& histFrom = from->getHistory();
    auto& histTo = to->getHistory();
    appendTransaction(fromAcc, histFrom.back().getType(), histFrom.back().getamount(), histFrom.back().getbalanceafter(), histFrom.back().getdatatime());
    appendTransaction(toAcc, histTo.back().getType(), histTo.back().getamount(), histTo.back().getbalanceafter(), histTo.back().getdatatime());
    return true;
}

void Bank::showAccountDetails(string accNum) {
    Account* acc = findAccount(accNum);
    if (acc) acc->ShowAccountInfo();
    else cout << "Account not found.\n";
}

void Bank::showTransactionHistory(string accNum, int count) {
    Account* acc = findAccount(accNum);
    if (acc) acc->ShowTransactionHistory(count);
    else cout << "Account not found.\n";
}