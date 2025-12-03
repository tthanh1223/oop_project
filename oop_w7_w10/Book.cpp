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
    virtual ~Book() {}
    string getName(){ return name;}
    string getAuthor(){ return author;}
    int getYear() {return year;}
    float getPrice() {return price;}
    virtual string getType() = 0;
    virtual string getSpecial() = 0;
};

class Fiction: public Book {
private:
    string award;
public:
    Fiction(string name, string author, int year, float price, string award): 
        Book(name, author, year, price), award(award) {}
    string getType() override {
        return "Fiction";
    }
    string getAward(){ return award;}
    string getSpecial() override {
        return getAward();
    }
};

class NonFiction: public Book {
private:
    string genre;
public:
    NonFiction(string name, string author, int year, float price, string genre): 
        Book(name, author, year, price), genre(genre) {}
    string getType() override {
        return "NonFiction";
    }
    string getGenre(){ return genre;}
    string getSpecial() override {
        return getGenre();
    }
};

class Comic: public Book {
private:
    string series;
public:
    Comic(string name, string author, int year, float price, string series): 
            Book(name, author, year, price), series(series) {}
    string getType() override {
        return "Comic";
    }
    string getSeries(){ return series;}
    string getSpecial() override {
        return getSeries();
    }
};
