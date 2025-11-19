#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;
template <class T>
class Matrix<T>{
private:
    int m;
    int n;
    vector<vector<T>> mat;
    // mat.size() = m; mat[i].size[n];
public:
    Matrix() : m(1), n(1), mat{{0.0}} {}
        
    Matrix(int m, int n, vector<vector<T>> data = {}){
        this->m = m;
        this->n = n;
        mat.resize(m, vector<T>(n, 0.0));  // Init zero
        for (int i = 0; i < m; i++){
            for (int j = 0; j < n; j++){
                mat[i][j] = data[i][j];
            }
        }
    }
    virtual ~Matrix(){};
    Matrix& operator=(const Matrix& other) {
        if (this != &other){
            m = other.m;
            n = other.n;
            mat = other.mat; //Vector deepcopy tu dong
        }
        return *this;
    }
    int getNumRows() const { return m; }
    int getNumCols() const { return n; }
    vector<T> get_row_data(int index){
        if (index >= 0 && index < m)
           return this->mat[index];
        return {};
    } 

    vector<T> get_col_data(int index){
        vector<T> col;
        if (index  >= 0 && index < n) {
            col.resize(m);
            for (int i = 0; i < m; ++i){
                col[i] = mat[i][index];
            }
        }
        return col;
    }

    T get(int i, int j){
        if (i >= 0 && i < m && j >= 0 && j < n)
            return mat[i][j];
        return 0.0;
    }
    void set(int i, int j, double val){
        if (i >= 0 && i < m && j >= 0 && j < n)
            mat[i][j] = val;
    }

    Matrix operator+(const Matrix& other) const {
        if (this->m != other.m  || this->n != other.n) {
            cout << "Khac kich thuoc" << endl;
            return Matrix(m, n);
        }
        vector<vector<T>> res(this->m, vector<T>(n, 0.0));
        for (int i = 0; i < m; i++){
            for (int j = 0; j < n; j++){
                res[i][j] = mat[i][j] + other.mat[i][j];
            }
        }
        return Matrix(m, n, res);
    }
    Matrix operator-(const Matrix& other) const {
        if (this->m != other.m  || this->n != other.n) {
            cout << "Khac kich thuoc" << endl;
            return Matrix(m, n);
        }
        vector<vector<T>> res(this->m, vector<T>(n, 0.0));
        for (int i = 0; i < m; i++){
            for (int j = 0; j < n; j++){
                res[i][j] = mat[i][j] - other.mat[i][j];
            }
        }
        return Matrix(m, n, res);
    }

    Matrix operator*(const Matrix& other) const {
        if (this->n != other.m){
            cout << "Khong the nhan" << endl;
            return Matrix(m, other.n);
        }
        int p = other.n;
        vector<vector<T>> res(m, vector<T>(p , 0.0));
        for (int i = 0; i < m; i++){
            for (int j = 0; j < p; j++){
                for (int k = 0; k < n; k++)
                    res[i][j] += mat[i][k] * other.mat[k][j];
            }
        }    
        return Matrix(m, p, res);
    }
    
    vector<T>& operator[](int i){
        if (i >= 0 && i < m) {
            return mat[i];
        }
        static vector<T> empty;  // Fallback
        return empty;
    }

    const vector<T>& operator[](int i) const {
        if (i >= 0 && i < m)
            return mat[i];
        static vector<T> empty;
        return empty;
    }
    

    Matrix transpose() const {
        vector<vector<T>> res(n, vector<T>(m, 0.0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                res[j][i] = mat[i][j];
            }
        }
        return Matrix(n, m, res);
    }
    
    friend ostream& operator<<(ostream& out, const Matrix& matrix) {
        for (int i = 0; i < matrix.m; ++i) {
            for (int j = 0; j < matrix.n; ++j) {
                out << setw(8) << fixed << setprecision(2) << matrix.mat[i][j];
            }
            out << endl;
        }
        return out;
    }

    // Operator >> (friend, nhập m n rồi data)
    friend istream& operator>>(istream& in, Matrix& matrix) {
        in >> matrix.m >> matrix.n;
        matrix.mat.resize(matrix.m, vector<T>(matrix.n, 0.0));
        for (int i = 0; i < matrix.m; ++i) {
            for (int j = 0; j < matrix.n; ++j) {
                in >> matrix.mat[i][j];
            }
        }
        return in;
    }
    
    bool readFromFile(string filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Loi mo file " << filename << " de doc!" << endl;
            return false;
        }

        // Đọc m n
        file >> m >> n;
        if (file.fail() || m <= 0 || n <= 0) {
            cout << "Loi doc kich thuoc m n!" << endl;
            file.close();
            return false;
        }

        // Resize mat
        mat.resize(m, vector<T>(n, 0.0));

        // Đọc data
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                file >> mat[i][j];
                if (file.fail()) {
                    cout << "Loi doc data tai [" << i << "][" << j << "]!" << endl;
                    file.close();
                    return false;
                }
            }
        }

        file.close();
        cout << "Da doc file " << filename << " thanh cong!" << endl;
        return true;
    }

    void ghiFile(string filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Loi mo file " << filename << "!" << endl;
            return;
        }
        file << m << " " << n << endl;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                file << mat[i][j] << " ";
            }
            file << endl;
        }
        file.close();
        cout << "Da ghi file " << filename << endl;
    }
};
int main() {
    // Test 2x2 A * B
    vector<vector<double>> dataA = {{1, 2}, {3, 4}};
    vector<vector<double>> dataB = {{5, 6}, {7, 8}};
    Matrix<double> A(2, 2, dataA);
    Matrix<double> B(2, 2, dataB);

    cout << "A:" << endl << A << endl;
    cout << "B:" << endl << B << endl;
    cout << "A * B:" << endl << (A * B) << endl;  // 19 22 / 43 50
    cout << "B * A:" << endl << (B * A) << endl;  // 23 34 / 31 46 (khác!)

    // Test [] modify
    A[0][0] = 10;
    cout << "A sau [0][0]=10:" << endl << A << endl;

    // Test file
    A.ghiFile("test.txt");
    Matrix C;
    C.readFromFile("test.txt");
    cout << "C sau doc file:" << endl << C << endl;

    // Test * fail
    vector<vector<double>> dataD = {{1, 2, 3}};  // 1x3
    Matrix D(1, 3, dataD);
    cout << "A * D (fail, 2x2 * 1x3):" << endl << (A * D) << endl;  // Warning + zero

    return 0;
}