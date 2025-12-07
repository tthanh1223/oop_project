#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <sstream>

using namespace std;

class Vehicle {
protected:
    string id;
    string brand;
    double baseRate;
public:
    Vehicle(string id, string brand, double rate): id(id), 
            brand(brand), baseRate(rate) {}
    virtual ~Vehicle() = default;
    virtual string getID(){ return id; }
    virtual string getBrand() {return brand; }
    virtual string getType() = 0;
    virtual double calculateRent() = 0;
    virtual void specialOutput() = 0;
    virtual void display() {
        cout << left << setw(10) << getID() << " | " 
            << left << setw(12) << getType() << " | "
            << left << setw(15) << getBrand() << " | "
            << left << setw(10) << fixed << setprecision(2) << calculateRent() << " | ";  
            specialOutput();
            cout << endl;
        }   
};


class Car : public Vehicle {
private:
    int numSeats;
public:
    Car(string id, string brand, double rate, int numSeats): 
        Vehicle(id, brand, rate), numSeats(numSeats) {}
    string getType() override { return "Car";}
    double calculateRent() override { 
        return baseRate + numSeats * 50;
    }
    void specialOutput() override {
        cout << "Seats: " << numSeats;
    }
};

class Truck: public Vehicle {
private:
    double loadCap;
public:
    Truck(string id, string brand, double rate, double loadCap): Vehicle(id, brand, rate), loadCap(loadCap) {}
    double calculateRent() override {
        return baseRate + loadCap * 20;
    }
    string getType() override { return "Truck";}
    void specialOutput() override {
        cout << "Load: " << loadCap << " tons";
    }
};

class Motorbike: public Vehicle {
private:
    int engineSize;
public:
    Motorbike(string id, string brand, double rate, int engineSize): Vehicle(id, brand, rate), engineSize(engineSize) {}
    double calculateRent() override {
        return baseRate + (engineSize > 150 ? 15 : 0);
    }
    string getType() override { return "Motorbike";}
    void specialOutput() override {
        cout << "Engine: " << engineSize << "cc";
    }
};

class RentalService {
private:
    vector<Vehicle*> lst;
public:
    void addVehicle(Vehicle* a){
        lst.push_back(a);
    }
    void displayAll() {
        cout << left << setw(10) << "ID" << " | "
            << left << setw(12) << "Type" << " | "
            << left << setw(15) << "Brand" << " | " 
            << left << setw(10) << "Price" << " | "
            << "Special Info" << endl;
        std::cout << std::string(100, '-') << std::endl;
        for (const auto veh: lst){
            veh -> display();
        }
    }
    double getTotalRevenue(){
        double s = 0;
        for (auto a: lst){
            s += a -> calculateRent();
        }
        return s;
    }
};

class Parser {
public:
    static Vehicle* parseVehicle(string input){
        string type, id, brand, baseRate, specialAttri;
        stringstream ss(input);
        getline(ss, type, ',');
        getline(ss, id, ',');
        getline(ss, brand, ',');
        getline(ss, baseRate, ',');
        getline(ss, specialAttri, ',');
        Vehicle* a = nullptr;
        if (type == "Car"){
            a = new Car(id, brand, stof(baseRate), stoi(specialAttri));
        }
        if (type == "Truck"){
            a = new Truck(id, brand, stof(baseRate), stof(specialAttri));
        }
        if (type == "Motorbike"){
            a = new Motorbike(id, brand, stof(baseRate), stoi(specialAttri));
        }
        return a;
    }
};
/* Yêu cầu:
   1. Vehicle: id (string), brand (string), baseRate (double).
   2. Car: thêm numSeats (int). Giá thuê = baseRate + numSeats * 50. Output Special: "Seats: <num>"
   3. Truck: thêm loadCapacity (double). Giá thuê = baseRate + loadCapacity * 20. Output Special: "Load: <num> tons"
   4. Motorbike: thêm engineSize (int). Giá thuê = baseRate + (engineSize > 150 ? 15 : 0). Output Special: "Engine: <num>cc"
   5. Parser: Định dạng input "Type,Brand,BaseRate,SpecificAttribute"
*/

int main() {
    int testID;
    std::cin >> testID;
    std::cout << "Test " << testID << ":" << std::endl;

    if (testID == 1) {
        // Test tính đa hình và getters
        Vehicle* v = new Car("C01", "Toyota", 500, 4);
        std::cout << v->getType() << " - " << v->getBrand() << " - " << v->calculateRent() << std::endl;
        
        v = new Truck("T01", "Hyundai", 800, 2.5);
        std::cout << v->getType() << " - " << v->getBrand() << " - " << v->calculateRent() << std::endl;
    }
    else if (testID == 2) {
        // Test RentalService và hiển thị bảng
        RentalService service;
        service.addVehicle(new Car("C02", "Honda", 600, 7));
        service.addVehicle(new Motorbike("M01", "Yamaha", 150, 155)); // 155cc
        service.addVehicle(new Truck("D213", "Thaco", 1000, 4.5));

        // Hiển thị bảng: ID | Type | Brand | RentPrice | Special Info
        // ID (10), Type (12), Brand (15), Price (10), Special (Remaining)
        service.displayAll(); 
    }
    else if (testID == 3) {
        // Test Parser
        std::vector<std::string> inputs = {
            "Car,C05,VinFast,700,5",           // ID: C05
            "Truck,T02,Kia,900,5.0",           // ID: T02
            "Motorbike,M03,Vision,100,110"     // ID: M03
        };

        RentalService service;
        for (const auto& s : inputs) {
            Vehicle* v = Parser::parseVehicle(s); // Trả về con trỏ Vehicle*
            service.addVehicle(v);
        }
        service.displayAll();
        // Yêu cầu thêm: Tính tổng tiền thuê của tất cả xe trong danh sách
        std::cout << "Total Revenue: " << service.getTotalRevenue() << std::endl;
    }

    return 0;
}