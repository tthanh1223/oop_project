#include <iostream>
#include <string>
#include <cmath>

using namespace std;

class ComplexNumber {
private:
    double thuc;
    double ao; 
public:
    ComplexNumber(): thuc(0), ao(0) {}
    ComplexNumber(double t, double a): thuc(t), ao(a) {}
    ComplexNumber(double t): thuc(t), ao(0) {}
    double getReal() const { return thuc; }
    double getIm() const { return ao; }
    void setReal(double n) { thuc = n;}
    void setIm(double n) { ao = n; }
    friend ostream& operator<<(ostream& out, const ComplexNumber& a){
        
        out << a.thuc ;
        if (a.ao > 0) {
            out << " + " << a.ao << "i";
        } else if (a.ao < 0) {
            out << " - " << abs(a.ao) << "i";
        }
        else {
            out << endl;
            return out;
        }
        out << endl;
        return out;
    }
    friend istream& operator>>(istream& in, ComplexNumber& a){
        in >> a.thuc >> a.ao;
        return in;
    }

    ComplexNumber& operator=(const ComplexNumber& other){
        if (this != &other){
            thuc = other.thuc;
            ao = other.ao;
        }
        return *this;
    }
    ComplexNumber operator+(const ComplexNumber& other) const {
        return ComplexNumber(getReal() + other.getReal(), getIm() + other.getIm());
    }
    ComplexNumber operator-(const ComplexNumber& other) const {
        return ComplexNumber(getReal() - other.getReal(), getIm() - other.getIm());
    }
    ComplexNumber operator*(const ComplexNumber& other) const {
        // a + bi * c + di = ac - bd + (ad + bc)i
        double n_thuc = getReal()*other.getReal() - getIm()*other.getIm();
        double n_ao = getReal()*other.getIm() + getIm()*other.getReal();
        return ComplexNumber(n_thuc, n_ao);
    }
    ComplexNumber getConjugate() const {
        return ComplexNumber(getReal(), -getIm());
    }
    ComplexNumber operator*(double k) const {
        return ComplexNumber(getReal() * k, getIm() * k);
    }

    ComplexNumber operator/(double k) const {
        if (fabs(k) < 1e-9)  // Fix: Nhất quán fabs
            return ComplexNumber(0, 0);
        return ComplexNumber(getReal() / k, getIm() / k);
    }

    ComplexNumber operator/(const ComplexNumber& other) const {
        // nhân liên hợp 
        ComplexNumber lien_hop = other.getConjugate();
        ComplexNumber n = *this * lien_hop;
        double mod2 = other.getReal() * other.getReal() + other.getIm() * other.getIm();
        if (fabs(mod2) < 1e-9)  // Check chia 0
            return ComplexNumber(0, 0);
        return n / mod2; 
    }
    bool operator==(const ComplexNumber& other) const {
        const double EPS = 1e-6;  // Epsilon cho double
        return (fabs(thuc - other.thuc) < EPS) && (fabs(ao - other.ao) < EPS);
    }
    bool operator!=(const ComplexNumber& other) const {
        return !(*this == other);
    }
};
int main(){
    ComplexNumber a ,b ;
    cin >> a >> b;
    cout << a << b << endl;
    ComplexNumber c, d;
    c = a + b;
    d = a - b;
    cout << c << d << endl;
    c = a*10;
    
    d = c / 2;
    cout << c << d << endl;

    ComplexNumber k;
    k = c/d;
    cout << k << endl;
    k = a/b;
    cout << k << endl;
    return 0;
}