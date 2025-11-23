#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;


class TaiKhoan {
protected:
    string ID;
    double balance;
    time_t start;
public:
    TaiKhoan(string id, double bal, time_t date): ID(id), balance(bal), start(date) {}
    virtual ~TaiKhoan() = default;
    double get_balance(){ return balance + cal_interest(); }
    virtual double cal_interest(time_t current) = 0;
};

class TaiKhoanTT: public TaiKhoan {
private:
    double rate;
public:
    TaiKhoanTT(string id, double bal, time_t date, double rate = 0.001): 
        TaiKhoan(id, bal, date), rate(rate) {}
    virtual double get_interest(time_t current){
        int days = difftime(current, start) / (60 * 60 * 24);
        return balance * days * rate / 365;
    }
};

class TaiKhoanTK: public TaiKhoan {
private:
    int ky_han;
    double rate;
public:
    TaiKhoanTK(string id, double bal, time_t date, double rate, int ky_han):
        TaiKhoan(id, bal, date), rate(rate), ky_han(ky_han) {}
    virtual double cal_interest(time_t current){
        int days = difftime(current, start) / (60 * 60 * 24);
        int months = difftime(current, start) / (60 * 60 * 24 * 30);
        if (months < ky_han)
            return balance * rate * months / 12;
        else
            return balance * 0.001 * days / 365;
    }
};

class TaiKhoanV: public TaiKhoan {
private:
    int ky_han;
    double rate;
    double penalty;
public:
    TaiKhoanV(string id, double bal, time_t date, int ky_han, double rate, double penalty):
            TaiKhoan(id, bal, date), ky_han(ky_han), rate(rate), penalty(penalty) {}
    virtual double cal_interest(time_t current){
        int months = difftime(current, start) / (60 * 60 * 24 * 30);
        double chua_dao_han = balance * (rate + 0.03) * months / 12;
        if (months <= ky_han)
            return chua_dao_han;
        else {
            int day_expired = difftime(current, start) / (60 * 60 * 24) - ky_han * 30;
            double lai_qua_han = (balance + chua_dao_han) * day_expired * 0.2/365;
            return chua_dao_han + (balance * 0.02) + lai_qua_han;
        }
    }
};

class KhachHang {
private:
    vector<TaiKhoan*> accs;
    string name;
    string address;
    string CCCD;
public:
    KhachHang(string name, string address, string CCCD): name(name), address(address), CCCD(CCCD) {}
    void add_acc(TaiKhoan* acc){
        accs.push_back(acc);
    }
    double get_balance(){
        double balance = 0;
        for (auto acc: accs)
            balance += acc->get_balance();
        return balance;
    }
};

class NganHang {
private:
    string name;
    vector<KhachHang*> cus;
public:
    NganHang(string name): name(name), cus({}) {}
    void add_cus(KhachHang* kh){
        cus.push_back(kh);
    }
    double get_balance(){
        double balance = 0;
        for (auto customer: cus)
            balance += customer->get_balance();
        return balance;
    } 
};

int main(){
    return 0;
}