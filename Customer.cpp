#include "Customer.h"
using namespace std;

Customer::Customer(string id, string name, string password)
    : id(id), name(name), password(password) {}

void Customer::addAccountNumber(string accNum) {
    accountNumbers.push_back(accNum);
}

string Customer::getId() const { return id; }
string Customer::getName() const { return name; }
string Customer::getPassword() const { return password; }
bool Customer::checkPassword(string pass) const { return password == pass; }
vector<string> Customer::getAccountNumbers() const { return accountNumbers; }