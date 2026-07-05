#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
using namespace std;

class Employee {
private:
    string username;
    string password;
    string name;

public:
    Employee(string username = "", string password = "", string name = "");

    string getUsername() const;
    string getPassword() const;
    string getName() const;
    bool checkPassword(string pass) const;
};

#endif