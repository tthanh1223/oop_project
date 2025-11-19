#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
class Student {
public:
    string _id;
    string _fullname;
    string _email;
public:
    Student();
    Student(string id, string fullname, string email);
};

Student::Student(){
    this->_id = "0";
    this->_fullname = "unknown";
    this->_email = "unk@gmail.com";
};

Student::Student(string id, string fullname, string email){
    this->_id = id;
    this->_fullname = fullname;
    this->_email = email;
};

class StudentProvider {
public:
    StudentProvider(){};
    static std::vector<Student> getAll();
};

vector<Student> StudentProvider::getAll(){
    vector<Student> res;
    ifstream inFile("student.inp");
    string line;
    string str_number_stu;
    getline(inFile, str_number_stu);
    int number_stu = stoi(str_number_stu);
    for (int i = 0; i < number_stu; i++){
        string id_line;
        getline(inFile, id_line);
        string fullname_line;
        getline(inFile, fullname_line);
        string email_line;
        getline(inFile, email_line);
        res.push_back(Student(id_line, fullname_line, email_line));
    }
    return res;
};

class StudentsToTableConverter {
private:
    std::vector<std::string> _headers;
    std::vector<int> _columnSizes;
public:
    StudentsToTableConverter();
    StudentsToTableConverter(std::vector<std::string> headers, 
        std::vector<int> columnSizes);
    std::string convert(std::vector<Student> students);

private: // Inner class
    class StudentToRowConverter {
    private:
        std::vector<int> _columnSizes;
        int order;
    public:
        StudentToRowConverter(){};
        StudentToRowConverter(std::vector<int> columnSizes);
        std::string convert(Student student);
    };
};

StudentsToTableConverter::StudentsToTableConverter(){
    _headers = {};
    _columnSizes = {};
};

StudentsToTableConverter::StudentsToTableConverter(vector<string> headers, vector<int> columnSizes){
    _headers = headers;
    _columnSizes = columnSizes;
};

StudentsToTableConverter::StudentToRowConverter::StudentToRowConverter(vector<int> columnSizes){
    this->_columnSizes = columnSizes;
};

string add_space(string str, int width){
    while (str.length() < width)
        str = " " + str;
    return str;
};

string StudentsToTableConverter::StudentToRowConverter::convert(Student student){
    
    string mssv = add_space(student._id, this->_columnSizes[1]);
    string name = add_space(student._fullname, this->_columnSizes[2]);
    string email = add_space(student._email, this->_columnSizes[3]);
    return mssv + "|" + name + "|" + email + "|";
};

string StudentsToTableConverter::convert(vector<Student> students){    
    string table_output = "";
    string header_line = "";
    string separator_line = "";
    for (int i = 0; i < this->_headers.size(); i++){
        header_line += add_space(this->_headers[i], this->_columnSizes[i]);
        separator_line += string(this->_columnSizes[i], '-');
        header_line += "|";
        separator_line += "-";
    }
    header_line = "|" + header_line;
    separator_line = "-" + separator_line;
    table_output += header_line + "\n";
    table_output += separator_line + "\n";
    StudentToRowConverter rowConvert(this->_columnSizes);
    for (int i = 0; i < students.size(); i++){
        Student current_stu = students[i];
        string stt = add_space(to_string(i+1), _columnSizes[0]);
        string student_data = rowConvert.convert(current_stu);
        table_output += "|" + stt + "|" + student_data ;
        if (i < students.size() - 1)
            table_output += "\n";
    }
    return table_output;
};
#include "main.h"
