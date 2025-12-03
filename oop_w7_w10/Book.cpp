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
    virtual void display() {
        std::cout << std::left << std::setw(10) << getType() << " | "
              << std::setw(24) << getName() << " | "
              << std::setw(18) << getAuthor() << " | "
              << std::setw(6) << getYear() << " | "
              << std::setw(10) << std::fixed << setprecision(2) << getPrice() << " | "
              << getSpecial() << std::endl;
    }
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

int main() {
    int testID;
    std::cin >> testID;
    std::cout << "Test " << testID << ":" << std::endl;
    
    std::cout << std::left << std::setw(10) << "Type" << " | "
              << std::setw(24) << "Name" << " | "
              << std::setw(18) << "Author" << " | "
              << std::setw(6) << "Year" << " | "
              << std::setw(10) << "Price" << " | "
              << "Special" << std::endl;
    std::cout << std::string(100, '-') << std::endl;

    Book* book;
    book = new Fiction("To Kill a Mockingbird", "Harper Lee", 1960, 18.99, "Pulitzer Prize");
    book->display();
    book = new NonFiction("Sapiens", "Yuval Noah Harari", 2011, 22.50, "History");
    book->display();
    book = new Comic("Spider-Man", "Stan Lee", 1962, 12.75, "Superhero");
    book->display();

    return 0;
}