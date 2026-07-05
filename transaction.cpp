#include"transaction.h"
#include<iostream>
#include<ctime>

using namespace std;

Transaction::Transaction(string type , double Amount , double balanceAfter) : type(type),amount(Amount), balanceafter(balanceAfter) {
    time_t now = time(0);
    dateTime= ctime(&now);
    
    if(!dateTime.empty()&&dateTime.back() == '\n'){
        dateTime.pop_back();
    }
}

Transaction::Transaction(string type , double Amount , double balanceAfter , string dateTime) : type(type),amount(Amount), balanceafter(balanceAfter), dateTime(dateTime){}


 void Transaction::display() const {
         cout << "[" << dateTime << "] " << type << ": $" << amount << endl;
    }

    string Transaction::getType() const { return type;}
    double Transaction::getamount() const {return amount;}
    double Transaction::getbalanceafter() const{return balanceafter;}
    string Transaction::getdatatime() const {return dateTime;}