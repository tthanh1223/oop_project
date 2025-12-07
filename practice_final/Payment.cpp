#include <string>
#include <iostream>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

class IPromotion {
public:
    virtual float calculate(float amount) = 0;
    virtual ~IPromotion() = default;
};

class NoDiscount: public IPromotion {
public:
    float calculate(float amount) override {return amount;}
};

class PercentageDiscount: public IPromotion {
private:
    float percent;
public:
    PercentageDiscount(float percent): percent(percent) {}
    float calculate(float amount) override {
        return amount - amount * percent/100 ; 
    }
};

class Payment {
protected:
    double amount;
    string transID;
    IPromotion* ip;
public:
    Payment(double amount, string transID): amount(amount), transID(transID) {
        ip = new NoDiscount();
    }
    virtual float calculateBaseAmount() = 0;
    virtual double getAmount() { return amount;}
    virtual string getID() { return transID; }
    virtual ~Payment() {
        if (ip) delete ip;
    }
    void setStrategy(IPromotion* newIP){
        if (ip) delete ip;
        ip = newIP;
    }
    float getFinalAmount() {
        return ip -> calculate(calculateBaseAmount());
    }
    virtual void display() {
        cout << left << setw(12) << getType() << " | "
            << left << setw(8) << getID() << " | "
            << left << setw(15) << fixed << setprecision(2) << getAmount() << " | "
            << left << setw(18) << fixed << setprecision(2) << getFinalAmount() << " | ";
        getSpecial();
        cout << endl;
    }
    virtual void getSpecial() = 0; 
    virtual string getType() = 0;
};

class Cash: public Payment {
public:
    Cash(double amount, string transID): Payment(amount, transID) {}
    string getType() override {
        return "Cash";
    } 
    void getSpecial() override {
        cout << "None";
    }
    float calculateBaseAmount() override {
        return amount;
    }
};

class CreditCard: public Payment {
private:
    string cardNumber;
public:
    CreditCard(double amount, string transID, string cardNumber): Payment(amount, transID),
        cardNumber(cardNumber) {}
    float calculateBaseAmount() override {
        return 0.02 * amount + 5 + amount;
    }
    string getType() override {
        return "Credit Card";
    } 
    void getSpecial() {
        cout << "Card ending in " << cardNumber.substr(cardNumber.size() - 4);
    }
};

class EWallet: public Payment {
private:
    string platform;
public:
    string getType() override {
            return "EWallet";
        } 
    EWallet(double amount, string transID, string platform):
        Payment(amount, transID), platform(platform) {}
    float calculateBaseAmount() override {
        return amount + amount * (amount > 50 ? 0.01 : 0);
    }
    void getSpecial() override {
        cout << "Platform: " << platform;
    }
};

class PaymentGateway {
private:
    vector<Payment*> lst;
public:
    ~PaymentGateway() {
        for (auto c: lst)
            delete c;
    }
    Payment* processString(string input) {
        stringstream ss(input);
        string type, amount, id, special;
        getline(ss, type, '|');
        getline(ss, amount, '|');
        getline(ss, id, '|');
        getline(ss, special, '|');
        Payment *p = nullptr;
        if (type == "Cash"){
            p = new Cash(stof(amount), id);
        }
        else if (type == "CreditCard"){
            p = new CreditCard(stof(amount), id, special);
        }
        else if (type == "EWallet"){
            p = new EWallet(stof(amount), id, special);
        }
        return p;
    }

    void addPayment(Payment *p){
        if (p) lst.push_back(p);
    }
    void printReport() {
        cout << left << setw(12) << "Type" << " | "
            << left << setw(8) << "ID" << " | "
            << left << setw(15) <<  "Original" << " | "
            << left << setw(18) << "Final Amount" << " | "
            << "Note" << endl;
        cout << string(100,'-') << endl;
        for (const auto v: lst)
            v -> display();
        cout << endl;
    }

    void applyDiscount(float percent) {
        for (auto p: lst){
            p -> setStrategy(new PercentageDiscount(percent));
        }
    }

    float getTotalRevenue() {
        float s = 0;
        for (const auto v: lst)
            s += v -> calculateBaseAmount();
        return s;
    }
};

int main() {
    int testID;
    std::cin >> testID;
    std::cout << "Test " << testID << ":" << std::endl;

    if (testID == 1) {
        // Test logic tính phí phức tạp
        Payment* p1 = new Cash(100.0, "C001"); 
        // Cash: 100
        std::cout << p1->getType() << ": " << p1->calculateBaseAmount() << "$" << std::endl;

        Payment* p2 = new CreditCard(100.0, "CC01", "4444555566667777"); 
        // Credit: 100 + (100*0.02) + 5 = 107
        std::cout << p2->getType() << ": " << p2->calculateBaseAmount() << "$" << std::endl;

        Payment* p3 = new EWallet(40.0, "EW01", "Momo");
        // Ewallet < 50: fee = 0 -> 40
        std::cout << p3->getType() << ": " << p3->calculateBaseAmount() <<  "$" <<std::endl;
    }
    else if (testID == 2) {
        // Test Parser & hiển thị
        PaymentGateway gateway;
        std::vector<std::string> data = {
            "Cash|500.0|T01|None",
            "CreditCard|1000.0|T02|1234123412349999",
            "EWallet|200.0|T03|ZaloPay"
        };

        for(auto& s : data) {
            Payment* p = gateway.processString(s);
            if(p) gateway.addPayment(p);
        }
        
        // Output table: Type | ID | Original | Final Amount | Note
        gateway.printReport(); 
    }
    else if (testID == 3) {
        // Test chức năng nâng cao: Khuyến mãi hàng loạt
        PaymentGateway gateway;
        gateway.addPayment(new CreditCard(200, "T1", "1111222233334444")); // Fee: 4+5=9 -> Total 209
        gateway.addPayment(new Cash(100, "T2")); // Total 100
        std::vector<std::string> data = {
            "Cash|500.0|T01|None",
            "CreditCard|1000.0|T02|1234123412349999",
            "EWallet|200.0|T03|ZaloPay"
        };
        for (auto &s: data){
            Payment* p = gateway.processString(s);
            if(p) gateway.addPayment(p);
        }
        gateway.printReport();

        // Apply 10% discount cho tất cả giao dịch (Giảm trên FinalAmount)
        gateway.applyDiscount(10.0); 

        // Credit: 209 - 20.9 = 188.1
        // Cash: 100 - 10 = 90
        gateway.printReport();
        
        // Tính tổng doanh thu thực tế
        std::cout << "Total Revenue: " << std::fixed << std::setprecision(2) 
                  << gateway.getTotalRevenue() << std::endl;
    }

    return 0;
}