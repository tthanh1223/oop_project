#ifndef _EMPLOYEE_H
#define _EMPLOYEE_H
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Employee {
private:
    std::string fullName;
    std::string employeeID;
    int age;
    std::string department;
    float salary;
public:
    Employee();
    Employee(std::string name, std::string id, int age, std::string department, float salary);
    void displayInfo();
    std::string getFullName();
    void setFullName(std::string name);
    std::string getEmployeeID();
    void setEmployeeID(std::string id);
    int getAge();
    void setAge(int age);
    std::string getDepartment();
    void setDepartment(std::string department);
    float getSalary();
    void setSalary(float salary);
};
#endif
Employee::Employee(){
    this->fullName = "";
    this->employeeID = "";
    this->age = 0;
    this->department = "";
    this->salary = 0;
};

Employee::Employee(std::string name, std::string id, int age, std::string department, float salary){
    this->fullName = name;
    this->employeeID = id;
    this->age = age;
    this->department = department;
    this->salary = salary;
}
void Employee::displayInfo(){
    cout << "Name: " << this->fullName << endl;
    cout << "Employee ID: " << this->employeeID << endl;
    cout << "Age: " << this->age << endl;
    cout << "Department: " << this->department << endl;
    cout << std::fixed << setprecision(2);
    cout << "Salary: " << this->salary << endl;
}

std::string Employee::getFullName(){
    return this->fullName;
};
void Employee::setFullName(std::string name){
    this->fullName = name;
};
std::string Employee::getEmployeeID(){
    return this->employeeID;
};
void Employee::setEmployeeID(std::string id){
    this->employeeID = id;
};
int Employee::getAge(){
    return this->age;
};
void Employee::setAge(int age){
    this->age = age;
};
std::string Employee::getDepartment(){
    return this->department;
};
void Employee::setDepartment(std::string department){
    this->department = department;
};
float Employee::getSalary(){
    return this->salary;
};
void Employee::setSalary(float salary){
    this->salary = salary;
};
#include "main.h"
// int main(){
//     Employee A("Thanh", "1231a", 19, "HR", 12200);
//     A.displayInfo();
//     return 0;
// }
// int main(){
//     Employee A("Thanh", "1231a", 19, "HR", 12200);
//     A.displayInfo();
//     return 0;
// }