#include <iostream>
#include <cmath>
using namespace std;

class Dathuc {
private:
    int degree;      
    float* heso;    

    void update_degree() {
        while (degree > 0 && heso[degree] == 0) {
            degree--;
        }
    }

public:
    Dathuc() {
        degree = 0;
        heso = new float[1];
        heso[0] = 0;
    }

    Dathuc(int d, const float arr[]) {
        degree = d;
        heso = new float[d + 1];
        for (int i = 0; i <= d; i++) {
            heso[i] = arr[i];
        }
        update_degree();
    }

    // Constructor sao chép (copy constructor)
    Dathuc(const Dathuc& other) {
        this->degree = other.degree;
        this->heso = new float[degree + 1];
        for (int i = 0; i <= degree; i++) {
            heso[i] = other.heso[i];
        }
    }

    // Toán tử gán (=)
    Dathuc& operator=(const Dathuc& other) {
        if (this != &other) {
            delete[] heso;
            degree = other.degree;
            heso = new float[degree + 1];
            for (int i = 0; i <= degree; i++) {
                heso[i] = other.heso[i];
            }
        }
        return *this;
    }

    // Destructor
    ~Dathuc() {
        if (heso != null)
            delete[] heso;  
    }

    // Toán tử nhập >>
    friend istream& operator>>(istream& in, Dathuc& src) {
        cout << "Nhap bac da thuc: ";
        in >> src.degree;
        delete[] src.heso; // xoá mảng cũ
        src.heso = new float[src.degree + 1];
        cout << "Nhap cac he so (tu bac 0 den bac " << src.degree << "): ";
        for (int i = 0; i <= src.degree; i++) {
            in >> src.heso[i];
        }
        src.update_degree();
        return in;
    }

    // Toán tử xuất <<
    friend ostream& operator<<(ostream& out, const Dathuc& src) {
        bool first = true;
        for (int i = src.degree; i >= 0; i--) {
            if (src.heso[i] != 0) {
                if (!first && src.heso[i] > 0)
                    out << "+";
                first = false;
                out << src.heso[i];
                if (i > 0) out << "x";
                if (i > 1) out << "^" << i;
                
            }
        }
        if (first) out << "0"; // tất cả hệ số = 0
        return out;
    }

    // Cộng hai đa thức
    Dathuc operator+(const Dathuc& P) const {
        int maxdeg = (degree > P.degree ? degree : P.degree);
        float* result = new float[maxdeg + 1];
        for (int i = 0; i <= maxdeg; i++) {
            float a = (i <= degree ? heso[i] : 0);
            float b = (i <= P.degree ? P.heso[i] : 0);
            result[i] = a + b;
        }
        Dathuc temp(maxdeg, result);
        delete[] result;
        return temp;
    }

    // Trừ hai đa thức
    Dathuc operator-(const Dathuc& P) const {
        int maxdeg = (degree > P.degree ? degree : P.degree);
        float* result = new float[maxdeg + 1];
        for (int i = 0; i <= maxdeg; i++) {
            float a = (i <= degree ? heso[i] : 0);
            float b = (i <= P.degree ? P.heso[i] : 0);
            result[i] = a - b;
        }
        Dathuc temp(maxdeg, result);
        delete[] result;
        return temp;
    }

    // Dathuc operator*(const Dathuc& P) const {
        
    // }

    float calculate(float x){
        float res = 0;
        for (int i = 0; i <= this->degree;i++){
            res += heso[i] * pow(x,i);
        }
        return res;
    }
};

int main() {
    Dathuc P1, P2;
    cout << "Nhap da thuc thu nhat:\n";
    cin >> P1;
    cout << "Nhap da thuc thu hai:\n";
    cin >> P2;
    float x1;
    cout << "Nhap x1:" << endl;
    cin >> x1;
    float P1_x1 = P1.calculate(x1);
    cout << P1_x1 << endl;
    float P2_x1 = P2.calculate(x1);
    cout << P2_x1 << endl;
    Dathuc Tong = P1 + P2;
    float Tong_x1 = Tong.calculate(x1);
    cout << Tong_x1 << endl;
    cout << (P1_x1 + P2_x1 == Tong_x1);
    Dathuc Hieu = P1 - P2;

    cout << "\nTong 2 da thuc: " << Tong << endl;
    cout << "Hieu 2 da thuc: " << Hieu << endl;

    return 0;
}
