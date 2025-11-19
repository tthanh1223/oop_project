#include <iostream>
#include <string>
#include <numeric>
#include <cmath>
using namespace std;
class Fraction{
    private:
        int tu;
        int mau;
    public:
        Fraction();
        Fraction(int num,int den);       
        std::string to_string();
        Fraction add(Fraction);
        Fraction subtract(Fraction);
        Fraction multiply(Fraction);
        Fraction divide(Fraction);
        void simplify();
        int getNumerator();
        void setNumerator(int);
        int getDenominator();
        void setDenominator(int);
        Fraction& operator++();
        Fraction operator++(int);      
friend ostream& operator<<(ostream &out, const Fraction &src);
};
ostream& operator<<(ostream &out, const Fraction &src){
    out << src.tu << "/" << src.mau;
    return out;
}
Fraction& Fraction::operator++(){
    tu += mau;
    return *this;
}
Fraction Fraction::operator++(int){
    Fraction temp(*this);
    ++(*this);
    return temp;
}
Fraction::Fraction(){
    tu = 0;
    mau = 1;
}
Fraction::Fraction(int num, int den){
    tu = num;
    mau = (den == 0 ? 1 : den);
}

void Fraction::simplify(){
    int g = gcd(tu, mau);
    tu /= g;
    mau /= g;
}
std::string Fraction::to_string(){
    string tuso = std::to_string(tu);
    string mauso = std::to_string(mau);
    return tuso + "/" + mauso;
}
Fraction Fraction::add(Fraction P){
    Fraction K(tu * P.mau + P.tu * mau,mau * P.mau);
    K.simplify();
    return K;
}
Fraction Fraction::subtract(Fraction P){
    Fraction K(tu*P.mau - P.tu * mau, mau * P.mau);
    K.simplify();
    return K;
}
Fraction Fraction::multiply(Fraction P){
    Fraction K(tu * P.tu, mau * P.mau);
    K.simplify();
    return K;
}
Fraction Fraction::divide(Fraction P){
    Fraction K(tu * P.mau, mau * P.tu);
    K.simplify();
    return K;
}
int Fraction::getNumerator() { return tu; }
void Fraction::setNumerator(int num) { tu = num; }
int Fraction::getDenominator() { return mau; }
void Fraction::setDenominator(int den) { if (den != 0) mau = den; }

int main(){
    int tu, mau;
    cin >> tu >> mau;
    Fraction a(tu,mau);
    cout << a << endl;
    Fraction b = ++a;
    cout << b << endl << a << endl;
    Fraction c = a++;
    cout << c << endl << a;   
}