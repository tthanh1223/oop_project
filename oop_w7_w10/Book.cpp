#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
class Book {
protected:
    string name;
    string author;
    int year;
    float price;
public:
    Book(string name, string author, int year, float price): name(name), author(author), year(year), price(price) {}
    string getName(){ return name;}
    string getAuthor(){ return author;}
    int getYear() {return year;}
    float getPrice() {return Price;}
    virtual string getType() = 0;
};

class Fiction: public Book {
private:
    string award;
public:
};

class NonFiction: public Book {

};

class Comic: public Book {

};