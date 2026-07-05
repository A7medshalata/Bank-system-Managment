#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

class Transaction {
    private:
    string type;
    double amount;
    double balanceafter;
    string dateTime;
    public:
    Transaction(string type,double Amount , double balanceafter);
    Transaction(string type,double Amount, double balanceafter, string datatime);
    void display() const;
    
    string getType() const;
    double getamount() const;
    double getbalanceafter() const;
    string getdatatime() const;
};



#endif