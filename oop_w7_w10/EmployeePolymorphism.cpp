#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <regex>
using namespace std;
class Object {
public:
    Object(){}
    virtual string toString() = 0;
};

class Employee: public Object {
public:
    Employee(): Object() {}
    virtual int salary() = 0;
};

class ProductEmployee: public Employee {
private:
    int _productCount;
    int _paymentPerProduct;
public:
    ProductEmployee(int c, int p): _productCount(c), _paymentPerProduct(p) {}
    int salary() override {
        return _productCount * _paymentPerProduct;
    }
    virtual string toString() override {
        return "Product employee";
    }
};

class DailyEmployee: public Employee {
private:
    int _dayCount;
    int _paymentPerDay;
public:
    DailyEmployee(int c, int d): _dayCount(c), _paymentPerDay(d) {}
    int salary() override {
        return _dayCount * _paymentPerDay; 
    }
    virtual string toString() override {
        return "Daily employee";
    }
};

class Manager: public Employee {
private:
    int _employeeCount;
    int _paymentPerEmployee;
    int _baseSalary;
public:
    Manager(int c, int e, int b): _employeeCount(c), _paymentPerEmployee(e), _baseSalary(b) {}
    int salary() override {
        return _employeeCount * _paymentPerEmployee + _baseSalary;
    }
    string toString() override {
        return "Manager";
    }
};
//=======================================//
namespace Utils {
    class String {
    public:
        static vector<string> split(string haystack, string needle) {
            vector<string> result;
            int startPos = 0;
            size_t foundPos = haystack.find(needle, startPos);

            while (foundPos != string::npos) {
                int count = foundPos - startPos;
                string token = haystack.substr(startPos, count);
                result.push_back(token);

                startPos = foundPos + needle.length();
                foundPos = haystack.find(needle, startPos);
            }

            // The remaining
            string token = haystack.substr(startPos, haystack.length() - startPos);
            result.push_back(token);

            return result;
        }
    };
}
class IParsable: public Object {
public:
    virtual string type() = 0;
    virtual Object* parse(string) = 0;
};

class DailyEmployeeParser: public IParsable {
    virtual Object* parse(string data){
        vector<string> tokens = Utils::String::split(data, ", ");
        int dayCount, payment;
        dayCount = stoi(tokens[0].substr(tokens[0].find("=")+1));
        payment = stoi(tokens[1].substr(tokens[1].find("=")+1));
        return new DailyEmployee(dayCount, payment);
    }
    virtual string toString(){
        return "DailyEmployeeParser";
    }
    string type() override { return "DailyEmployee"; }

};

class ProductEmployeeParser: public IParsable {
    virtual Object* parse(string data){
        vector<string> tokens = Utils::String::split(data, ", ");
        int productCount, payment;
        productCount = stoi(tokens[0].substr(tokens[0].find("=")+1));
        payment = stoi(tokens[1].substr(tokens[1].find("=")+1));
        return new ProductEmployee(productCount, payment);
    }
    virtual string toString(){
        return "ProductEmployeeParser";
    }
    string type() override { return "ProductEmployee"; }

};

class ManagerParser: public IParsable {
    virtual Object* parse(string data){
        vector<string> tokens = Utils::String::split(data, ", ");
        int employeeCount, payment, base;
        employeeCount = stoi(tokens[0].substr(tokens[0].find("=")+1));
        payment = stoi(tokens[1].substr(tokens[1].find("=")+1));
        base = stoi(tokens[2].substr(tokens[2].find("=")+1));
        return new Manager(employeeCount, payment, base);
    }
    virtual string toString(){
        return "ManagerParser";
    }
    string type() override { return "Manager"; }

};

//=================================//

class ParserFactory: public Object {
private:
	map<string, IParsable*> _container;

public:
	void registerWith(IParsable* parser);
	IParsable* create(string type);
	virtual string toString(){
        return "ParserFactory";
    };
};

void ParserFactory::registerWith(IParsable* parser) {
    _container[parser->type()] = parser;
}


IParsable* ParserFactory::create(string type) {
	return _container[type];
}

//===========================//

class NumberFormatInfo: public Object {
private:
	string _currencyDecimalSeparator = ".";
	string _currencySymbol = "d";

	// https://stackoverflow.com/questions/17459450/how-to-determine-currency-symbol-position-for-a-culture
	int _currencyPositive = 3;				// 0		1		2		3
	string _currencyPositiveFormat = "n $"; // "$n"		"n$"	"$ n"	"n $"
public:
	string currencyDecimalSeparator() { return _currencyDecimalSeparator;};
	string currencySymbol() {return _currencySymbol;}
	int currencyPositive() { return _currencyPositive; }
	string currencyPositiveFormat(){ return _currencyPositiveFormat;};
public:
	string toString(){ return "NumberFormatInfo";}
};

//====================//
class Integer: public Object {
private:
    int _value;
public:
    Integer(): _value(0) {}
    Integer(int a): _value(a) {}
    int value(){ return _value; }
    virtual string toString(){ return "Integer"; }

};

class IntegerToCurrencyConverter: public Object {
public:
    string convert(Object* object) {
        auto number = dynamic_cast<Integer*>(object);
        if (!number) return "Invalid object";  // fix #1

        int value = number->value();
        if (value == 0) return "0 d";          // fix #3

        stringstream builder;
        NumberFormatInfo info;
        int count = 0;

        while (value != 0) {
            int lastDigit = value % 10;
            builder << lastDigit;

            count++;

            if (count == 3 && value / 10 != 0) {   // tránh thêm separator ở đầu
                builder << info.currencyDecimalSeparator();
                count = 0;
            }

            value /= 10;
        }

        string numberSeparated = builder.str();
        reverse(numberSeparated.begin(), numberSeparated.end());

        string format = info.currencyPositiveFormat(); 
        string symbol = info.currencySymbol(); 

        string result = regex_replace(format, regex("n"), numberSeparated);
        result = regex_replace(result, regex("\\$"), symbol);

        return result;
    }

    virtual string toString(){ 
        return "IntegerToCurrencyConverter"; 
    }
};


int main()
{
		ParserFactory factory;
    factory.registerWith(new DailyEmployeeParser());
    factory.registerWith(new ProductEmployeeParser());
    factory.registerWith(new ManagerParser());

    vector<string> lines = {
        "ProductEmployee productCount=790, paymentPerProduct=20000",
        "DailyEmployee dayCount=20, paymentPerPay=1000000",
        "ProductEmployee productCount=810, paymentPerProduct=19000",
        "ProductEmployee productCount=900, paymentPerProduct=18000",
        "Manager employeeCount=49, paymentPerEmployee=500000, baseSalary=6000000",
        "DailyEmployee dayCount=22, paymentPerPay=1100000",
        "Manager employeeCount=37, paymentPerEmployee=500000, baseSalary=7000000",
        "DailyEmployee dayCount=0, paymentPerPay=1500000",
        "Manager employeeCount=0, paymentPerEmployee=500000, baseSalary=5000000"
    };

    vector<Employee*> employees;

    for (string line : lines) {// "ProductEmployee productCount=790, paymentPerProduct=20000"
        int splitPosition = line.find_first_of(" ");
        string type = line.substr(0, splitPosition); // type = "ProductEmployee" 
        IParsable* parser = factory.create(type); // TODO check for nullptr   

			 // data = "productCount=790, paymentPerProduct=20000",
        string data = line.substr(splitPosition + 1, line.length() - splitPosition - 1);
        Employee* employee = dynamic_cast<Employee*>(parser->parse(data));
        employees.push_back(employee);
    }
		
		IntegerToCurrencyConverter converter;

    for (auto& employee : employees) {
				Integer* value = new Integer(employee->salary());
        cout << employee->toString() << ", salary:" 
             << converter.convert(value) << endl;
    }
}