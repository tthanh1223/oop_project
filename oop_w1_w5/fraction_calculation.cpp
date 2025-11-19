#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <numeric>
using namespace std;
class Fraction {
private:
    int tu;
    int mau;
public:
    Fraction(int num = 0, int denom = 1);
    void simplify();
    Fraction operator+(const Fraction& other) const;
    bool operator<(const Fraction& other) const;
    void output() const;
    friend std::ostream& operator<<(std::ostream &os, const Fraction& frac);
};

Fraction::Fraction(int num, int denom){
    this -> tu = num;
    this -> mau = (denom == 0 ? 1 : denom);
    simplify();
}

int find_gcd(int a, int b){
    a = abs(a);
    b = abs(b);
    while(a != 0){
        int temp = a;
        a = b % a;
        b = temp;
    }
    return b;
}

void Fraction::simplify(){
    int ucln = find_gcd(this->tu, this->mau);
    this->tu /= ucln;
    this->mau /= ucln;
}

Fraction Fraction::operator+(const Fraction& other) const {
    int new_num = this->tu * other.mau + other.tu * this->mau;
    int new_denom = this->mau * other.mau;
    return Fraction(new_num, new_denom);
}

bool Fraction::operator<(const Fraction& other) const {
    return (this->tu * other.mau < this->mau * other.tu);
}


void Fraction::output() const {
    cout << std::to_string(tu) << "/" << std::to_string(mau);
}
ostream& operator<<(std::ostream& os, const Fraction& frac){
    os << frac.tu << "/" << frac.mau;
    return os;
}

class FractionArray {
private:
    vector<Fraction> arr;   
public:
    void loadFromFile(const std::string& filename);
    Fraction sum() const;
    Fraction max() const;
    Fraction min() const;
    void sortArray();
    void output() const;
};

void FractionArray::loadFromFile(const std::string& filename){
    std::ifstream inFile(filename);
    string line;
    while(getline(inFile, line)){
        int pos = line.find(" ");
        int tu = stoi(line.substr(0,pos));
        int mau = stoi(line.substr(pos + 1));
        this->arr.push_back(Fraction(tu, mau));
    }
}

Fraction FractionArray::sum() const {
    Fraction res(0,1);
    for (int i = 0; i < this->arr.size(); i++){
        res = res + arr[i];
    }
    return res;
}

Fraction FractionArray::max() const {
    if (this->arr.empty()) {
        return Fraction(0, 1); 
    }
    Fraction res = this->arr[0];
    for (int i = 0; i < this->arr.size(); i++){
        if (res < arr[i])
            res = arr[i];
    }
    return res;
}

Fraction FractionArray::min() const {
    if (this->arr.empty()) {
        return Fraction(0, 1); 
    }
    Fraction res = this->arr[0];
    for (size_t i = 1; i < this->arr.size(); i++) {
        if (this->arr[i] < res) {
            res = this->arr[i];
        }
    }
    return res;
}

void FractionArray::sortArray() {
    for (int i = this->arr.size() - 1; i > 0; i--){
        bool swapped = false;
        for (int j = 0; j < i; j++){
            if (this->arr[j+1] < this->arr[j]){
                swap(arr[j], arr[j+1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void FractionArray::output() const {
    for (int i = 0; i < this->arr.size(); i++) {
        std::cout << this->arr[i] << endl;
    }
}

#include "main.h"