#include "Employee.h"
using namespace std;

Employee::Employee(string username, string password, string name)
    : username(username), password(password), name(name) {}

string Employee::getUsername() const { return username; }
string Employee::getPassword() const { return password; }
string Employee::getName() const { return name; }
bool Employee::checkPassword(string pass) const { return password == pass; }