#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;
class Book {
protected:
    string name;
};

class Fiction: public Book {

};

class NonFiction: public Book {

};

class Comic: public Book {

};