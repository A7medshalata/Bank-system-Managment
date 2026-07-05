# include "Account.h"
#include <iostream>
using namespace std;

Account::Account() : balance(0) {}

Account::Account(string accNum, string ownerId, string ownerName, double intialBalance, bool isNew) : accountNumber(accNum), OwnerId(ownerId), Ownername(ownerName), balance(intialBalance){
    if(isNew && intialBalance > 0)
      addTransactionRecord("Intial Deposit", intialBalance);
}
    void Account::deposit(double amount){
        balance += amount;
        addTransactionRecord(" Deposit " , amount);
    }

bool Account::Withdraw(double amount){
    if(amount > balance) return false;
    balance -= amount;
    addTransactionRecord("Withdraw", amount);
    return true;
}

void Account::addTransactionRecord(string type, double amount){
    history.push_back(Transaction(type,amount,balance));
}

void Account::loadTransactionRecord(string type, double amount, double balanceAfter, string dateTime) {
    history.push_back(Transaction(type, amount, balanceAfter, dateTime));
}

double Account::getBalance() const { return balance; }
string Account::getAccountNumber() const { return accountNumber; }
string Account::getOwnerId() const { return OwnerId; }
string Account::getOwnerName() const { return Ownername; }
const vector<Transaction>& Account::getHistory() const { return history; }

void Account::ShowAccountInfo() const {
    cout << "----------------------------------\n";
    cout << "Account Number : " << accountNumber << endl;
    cout << "Owner Name     : " << Ownername << endl;
    cout << "Balance        : " << balance << endl;
    cout << "----------------------------------\n";
}

void Account::ShowTransactionHistory(int count) const {
    cout << "Recent Transactions for Account " << accountNumber << ":\n";
    int start = (history.size() > (size_t)count) ? history.size() - count : 0;
    for (size_t i = start; i < history.size(); i++)
        history[i].display();
}