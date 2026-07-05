#ifndef ACCOUNT_H
#define ACCOUNT_H

#include<string>
#include<vector>
#include"transaction.h"
using namespace std;

class Account {
private:
string accountNumber;
string OwnerId;
string Ownername;
double balance;
vector<Transaction> history;

public:
Account ();
Account(string accNum, string ownerId, string Ownername, double  intialbalance, bool isnew=true);

void deposit(double amount);
bool Withdraw(double amount);
void addTransactionRecord(string type, double amount);
void loadTransactionRecord(string type, double amount, double balanceAfter, string dateTime );

double getBalance() const;
string getAccountNumber() const;
string getOwnerId() const;
string getOwnerName() const;
const vector<Transaction>& getHistory() const;

void ShowAccountInfo() const;
void ShowTransactionHistory(int count = 5) const;
};

#endif