#include<sstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    std::string a("Fiction,1984,George Orwell,1949,15.00,Dystopian");
    string type, name, author, year, price, special;
    std::stringstream ss(a);
    getline(ss, type, ',');
    getline(ss, name, ',');
    getline(ss, author, ',');
    getline(ss, year, ',');
    getline(ss, price, ',');
    getline(ss, special);
    cout << type << "|" << name << "|" << author << "|" << year << "|" <<  price << "|" << special;
    return 0;
}