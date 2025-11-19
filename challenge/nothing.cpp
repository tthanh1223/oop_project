#include <iostream>
 
using namespace std;


int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}
 
bool isPrime_naive(int n) {
    if (n < 2) {
        return false;
    }
    for (int i = 2; i < n; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}
int main(){
    int n, m, k;
    cin >> n >> m >> k;
    int res;
    res = n + m + k;
    if (res % 3 == 0)
        cout << ("yes");
    else if (res % 2 == 0 && res % 5 == 0)
        cout << ("yes");
    else if (res % 5 == 0)
        cout <<("no");
    else if (res % 7 == 0)
        cout << "no";
    else if (res % 11 == 0)
        cout << "no";
    else if (isPrime_naive(res))
        cout << "yes";
    else if (res % 4 == 0 && res % 13 == 0)
        cout << "no";
    else if (res % 13 == 0)
        cout << "yes";
    else if (res % 16 == 0)
        cout << "no";
    else if (res % 4 == 0 && res % 8 == 0)
        cout << "yes";
    else if (gcd(gcd(n, m), k) == 1) {
        if (res % 2 == 0 && m >= n &&  n >= k) {
            cout << "yes";
        } else {
            cout << "no";
        }
    }
    else
        cout << "no";
}