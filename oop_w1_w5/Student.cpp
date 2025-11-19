#ifndef _STUDENT_H
#define _STUDENT_H
#include <iostream>
#include <string>
#include <iomanip>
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
    std::string getAddress();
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
    cout << std::fixed << setprecision(3);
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
std::string Student::getAddress(){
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
#include "main.h"
// int main(){
//     Student a("Vo Thai Thanh", "24SS",19, "954/18 Quang Trung", 3.9);
//     a.displayInfo();
//     a.setFullName("To Le Ngoc Khanh");
//     a.setStudentID("21234AS");
//     a.setAge(20);
//     a.setAddress("Ta Quang Buu");
//     a.setGPA(3.6);
//     a.displayInfo();
//     return 0;
// }