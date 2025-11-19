/*Sắp xếp một dãy các phần tử, kiểu dữ liệu có thể là: Số nguyên, ký tự, phân số, xâu ký tự.

Input
Dòng đầu chứa yêu cầu sắp xếp: orderType T với orderType là "increase" hoặc "decrease" tương ứng là yêu cầu sắp tăng hay giảm; T là int, char, fraction, string là kiểu dữ liệu của các phần tử trong dãy.
Dòng thứ hai chứa n
 là số lượng phần tử của dãy.
Mỗi dòng trong số n
 dòng tiếp theo chứa một phần tử của dãy. Với phân số, định dạng nhập vào ab
 là a
 b
.
Output
Ghi n
dòng là các phần tử sau khi sắp xếp, theo định dạng như đầu vào.*/


#include <iostream>
#include <vector>
#include <string>
using namespace std;
template <typename T>
void bubble_sort_increase(vector <T> &arr){
    for (int i = arr.size() -1; i > 0; i--){
        bool swapped = false;
        for (int j = 0; j < i; j++){
            if (arr[j] > arr[j+1]){
                swap(arr[j], arr[j+1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
struct fraction {
    int tu;
    int mau;
};
double value(const fraction &f1){
    return (double)f1.tu/f1.mau;
}

bool compare_fraction(const fraction &f1,const fraction &f2){
    return value(f1) > value (f2);
}

void sort_fraction(vector <fraction> &arr){
    for (int i = arr.size() -1; i > 0; i--){
        bool swapped = false;
        for (int j = 0; j < i; j++){
            if (compare_fraction(arr[j], arr[j+1])){
                swap(arr[j], arr[j+1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main(){
    string orderType, T;
    cin >> orderType >> T;
    int n;
    cin >> n;
    if (T == "int" ){
        vector <int> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        bubble_sort_increase(arr);
        if (orderType == "increase"){
            for (int i = 0; i < n; i++) cout << arr[i] << endl;
        }
        else {
            for (int i = n - 1; i >= 0; i--) cout << arr[i] << endl;
        }
    }
    else if (T == "char"){
        vector <char> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        bubble_sort_increase(arr);
        if (orderType == "increase"){
            for (int i = 0; i < n; i++) cout << arr[i] << endl;
        }
        else {
            for (int i = n - 1; i >= 0; i--) cout << arr[i] << endl;
        }
    }
    else if (T == "string"){
        vector <string> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        bubble_sort_increase(arr);
        if (orderType == "increase"){
            for (int i = 0; i < n; i++) cout << arr[i] << endl;
        }
        else {
            for (int i = n - 1; i >= 0; i--) cout << arr[i] << endl;
        }
    }
    else if (T == "fraction"){
        vector <fraction> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i].tu >> arr[i].mau;
        sort_fraction(arr);
        if (orderType == "increase"){
            for (int i = 0; i < n; i++) cout << arr[i].tu << " " << arr[i].mau << endl;
        }
        else {
            for (int i = n - 1; i >= 0; i--) cout << arr[i].tu << " " << arr[i].mau << endl;
        }
    }
    return 0;
}
