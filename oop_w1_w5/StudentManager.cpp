#ifndef _STUDENT_H
#define _STUDENT_H
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;
class Student {
private:
    std::string fullName;
    std::string studentID;
    int age;
    std::string address;
    float gpa;
public:
    Student(); 
    Student(std::string name, std::string id, int age, std::string address, float gpa);
    void displayInfo();
    std::string getFullName();
    void setFullName(std::string name);
    std::string getStudentID();
    void setStudentID(std::string id);
    int getAge();
    void setAge(int age);
    std::string getDepartment();
    void setAddress(std::string address);
    float getGPA();
    void setGPA(float gpa);
};
#endif

Student::Student(){
    fullName = "";
    studentID = "";
    age = 0;
    address = "";
    gpa = 0;
};

Student::Student(std::string name, std::string id, int age, std::string address, float gpa){
    this->fullName = name;
    this->studentID = id;
    this->age = age;
    this->address = address;
    this->gpa = gpa;
}
void Student::displayInfo(){
    cout << "Name: " << this->fullName << endl;
    cout << "Student ID: " << this->studentID << endl;
    cout << "Age: " << this->age << endl;
    cout << "Address: " << this->address << endl;
    cout << "GPA: " << this->gpa << endl;
}

std::string Student::getFullName(){
    return this->fullName;
};
void Student::setFullName(std::string name){
    this->fullName = name;
};
std::string Student::getStudentID(){
    return this->studentID;
};
void Student::setStudentID(std::string id){
    this->studentID = id;
};
int Student::getAge(){
    return this->age;
};
void Student::setAge(int age){
    this->age = age;
};
std::string Student::getDepartment(){
    return this->address;
};
void Student::setAddress(std::string address){
    this->address = address;
};
float Student::getGPA(){
    return this->gpa;
};
void Student::setGPA(float gpa){
    this->gpa = gpa;
};


class EmployeeManager {
private:
    std::vector<Student> employees;
public:
    EmployeeManager();
    void addStudent(const Student& student);
    void removeStudent(const std::string& studentID);
    void displayAllStudents();
    Student findStudentByID(const std::string& studentID);
};

// có cần viết hàm đọc input không?

EmployeeManager::EmployeeManager(){
    this->employees = {};
};

void EmployeeManager::addStudent(const Student& student){
    this->employees.push_back(student);
};

void EmployeeManager::removeStudent(const std::string& studentID){
    // find index of that student
    int index = 0;
    for (auto& student: this->employees){
            if (student.getStudentID() == studentID)
                break;
            else
                index += 1;
    }
    this->employees.erase(this->employees.begin() + index);
};

void EmployeeManager::displayAllStudents(){
    for (int i = 0; i < this->employees.size(); i++){
        employees[i].displayInfo();
        if (i != this->employees.size() - 1)
            cout << "--------------------" << endl;
    }
};

Student EmployeeManager::findStudentByID(const std::string& studentID){
    for (auto& student: this->employees){
            if (student.getStudentID() == studentID)
                return student;
    }
    return Student();

};
#include "main.h"
// int main() {
//     EmployeeManager A;
//     A.addStudent(Student("Vo Thanh","24122023", 19,"Quang Trung",3.9));
//     A.addStudent(Student("TLN Khanh", "21112005", 20, "Ta Quang Buu", 4.0));
//     A.displayAllStudents();
//     A.removeStudent("24122023");
//     A.displayAllStudents();
//     Student b = A.findStudentByID("21112005");
//     b.displayInfo();
//     return 0;
// }