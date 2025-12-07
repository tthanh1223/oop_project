#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
using namespace std;
class Book {
protected:
    string name;
    string author;
    int year;
    float price;
    string special;
public:
    Book(string name, string author, int year, float price, string special): name(name), author(author), year(year), price(price), special(special) {}
    virtual ~Book() {}
    string getName(){ return name;}
    string getAuthor(){ return author;}
    int getYear() {return year;}
    float getPrice() {return price;}
    virtual string getType() = 0;
    string getSpecial() {return special;}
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
public:
    Fiction(string name, string author, int year, float price, string award): 
        Book(name, author, year, price, award) {}
    string getType() override {
        return "Fiction";
    }
};

class NonFiction: public Book {
public:
    NonFiction(string name, string author, int year, float price, string genre): 
        Book(name, author, year, price, genre) {}
    string getType() override {
        return "NonFiction";
    }
};

class Comic: public Book {
public:
    Comic(string name, string author, int year, float price, string series): 
            Book(name, author, year, price, series) {}
    string getType() override {
        return "Comic";
    }
};

class Library {
private:
    vector<Book*> lst;
public:
    Library(): lst({}) {}
    void addBook(Book* book){
        lst.push_back(book);
    }
    void display(){
        std::cout << std::left << std::setw(10) << "Type" << " | "
              << std::setw(24) << "Name" << " | "
              << std::setw(18) << "Author" << " | "
              << std::setw(6) << "Year" << " | "
              << std::setw(10) << "Price" << " | "
              << "Special" << std::endl;
        std::cout << std::string(100, '-') << std::endl;
        for (const auto book: lst){
            book->display();
        }
    }
};

class Parser {
public:
    static Book* parseBook(string input){
        string type, name, author, year, price, special;
        stringstream ss(input);
        getline(ss, type, ',');
        getline(ss, name, ',');
        getline(ss, author, ',');
        getline(ss, year, ',');
        getline(ss, price, ',');
        getline(ss, special);
        Book* book;
        if (type == "Fiction")
            book = new Fiction(name, author, stoi(year), stof(price), special);
        if (type == "NonFiction")
            book = new NonFiction(name, author, stoi(year), stof(price), special);
        if (type == "Comic")
            book = new Comic(name, author, stoi(year), stof(price), special);
        return book;
    }
};



int main() {
    int testID;
    std::cin >> testID;
    std::cout << "Test " << testID << ":" << std::endl;

    Library library;
    library.addBook(new Fiction("To Kill a Mockingbird", "Harper Lee", 1960, 18.99, "Pulitzer Prize"));
    library.addBook(new NonFiction("Sapiens", "Yuval Noah Harari", 2011, 22.50, "History"));
    library.addBook(new Comic("Spider-Man", "Stan Lee", 1962, 12.75, "Superhero"));

    std::vector<std::string> inputs = {
        "Fiction,1984,George Orwell,1949,15.00,Dystopian",
        "NonFiction,Educated,Tara Westover,2018,20.00,Memoir",
        "Comic,Batman,Bob Kane,1939,13.99,Detective"
    };

    for (const auto& input : inputs) {
        Book* book = Parser::parseBook(input);
        library.addBook(book);
    }

    library.display();

    return 0;
}