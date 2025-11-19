#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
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

class EmployeeManager {
private:
    std::vector<Employee> employees;
public:
    EmployeeManager();
    void addEmployee(const Employee& employee);
    void removeEmployee(const std::string& employeeID);
    void displayAllEmployees();
    Employee findEmployeeByID(const std::string& employeeID);
};

// có cần viết hàm đọc input không?

EmployeeManager::EmployeeManager(){
    this->employees = {};
};

void EmployeeManager::addEmployee(const Employee& employee){
    this->employees.push_back(employee);
};

void EmployeeManager::removeEmployee(const std::string& employeeID){
    int index = 0;
    for (auto& employee: this->employees){
            if (employee.getEmployeeID() == employeeID)
                break;
            else
                index += 1;
    }
    this->employees.erase(this->employees.begin() + index);
};

void EmployeeManager::displayAllEmployees(){
    for (int i = 0; i < this->employees.size(); i++){
        employees[i].displayInfo();
        if (i != this->employees.size() - 1)
            cout << "==============================" << endl;
    }
};

Employee EmployeeManager::findEmployeeByID(const std::string& employeeID){
    for (auto& employee: this->employees){
            if (employee.getEmployeeID() == employeeID)
                return employee;
    }
    return Employee();

};
#include "main.h"
// int main(){
//     EmployeeManager a;
//     return 0;
// }