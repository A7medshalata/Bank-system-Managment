#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
using namespace std;

class Customer {
private:
    string id;
    string name;
    string password;
    vector<string> accountNumbers;

public:
    Customer(string id = "", string name = "", string password = "");

    void addAccountNumber(string accNum);

    string getId() const;
    string getName() const;
    string getPassword() const;
    bool checkPassword(string pass) const;
    vector<string> getAccountNumbers() const;
};

#endif