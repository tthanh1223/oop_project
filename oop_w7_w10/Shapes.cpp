#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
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
class Object
{
public:
    Object(){};
    virtual string toString() = 0;
};

//=======================//
class IShape : public Object
{
public:
    IShape(): Object() {};
    virtual double area() = 0;
    virtual double perimeter() = 0;
};
const double PI = acos(-1);
class Circle : public IShape
{
private:
    double _radius;

public:
    Circle(double r): _radius(r) {}
    virtual double area()
    {
        return _radius * _radius * PI;
    }
    virtual double perimeter()
    {
        return 2 * _radius * PI;
    }
    virtual string toString()
    {   
        return "Circle";
    }
};

class Rectangle : public IShape
{
private:
    double _width;
    double _height;

public:
    Rectangle(): IShape(){}
    Rectangle(double w, double h): _width(w), _height(h) {}
    virtual double area()
    {
        return _width * _height;
    }
    virtual double perimeter()
    {
        return (_width + _height) * 2;
    }
    virtual string toString(){
        return "Rectangle";
    }
};

class Square : public IShape
{
private:
    double _a;

public:
    Square(double a): _a(a) {}
    virtual double area()
    {
        return _a * _a;
    }
    virtual double perimeter()
    {
        return _a * 4;
    }
    virtual string toString(){
        return "Square";
    }
};

//=====================//

class IParsable : public Object
{
public:
    virtual Object *parse(string) = 0;
};

class RectangleParser: public IParsable {
public:
    RectangleParser(): IParsable(){};
    virtual Object *parse(string type){
        vector<string> tokens = Utils::String::split(type, ", ");
        int w, h;
        w = stoi(tokens[0].substr(tokens[0].find("=")+1));
        h = stoi(tokens[1].substr(tokens[1].find("=")+1));
        Object* a;
        a = new Rectangle(w,h);
        return a;
    }
    virtual string toString() { return "RectangleParser";}
};

class SquareParser: public IParsable {
public:
    SquareParser(): IParsable(){};
    virtual Object *parse(string type){
        int a;
        a = stoi(type.substr(type.find("=")+1));
        return new Square(a);
    }
    virtual string toString() { return "SquareParser";}
};

class CircleParser: public IParsable {
public:
    CircleParser(): IParsable(){};
    virtual Object *parse(string type){
        int a;
        a = stoi(type.substr(type.find("=")+1));
        return new Circle(a);
    }
    virtual string toString() { return "CircleSquare";}
};

//=====================//

class ParserFactory: public Object {
public:
    ParserFactory(){};
    IParsable* create(string);
    virtual string toString(){
        return "ParserFactory";
    }
};

IParsable* ParserFactory::create(string type) {
    map<string, IParsable*> container = {
        {"Rectangle", new RectangleParser()},
        {"Square", new SquareParser()},
        {"Circle", new CircleParser()}
    };
    IParsable* result = container [type];

    return result;
}
// int main() {
//     vector<string> lines = {
//         "Square: a=12",
//         "Circle: r=12",
//         "Square: a=7",
//         "Rectangle: w=3, h=4",
//         "Rectangle: w=6, h=8",
//         "Circle: r=5",
//         "Square: a=8"
//     };

//     ParserFactory factory;
//     vector<IShape*> shapes;

//     for (auto& line : lines) {
//         // Example: line = "Square: a=12"
//         vector<string> tokens = Utils::String::split(line, ": ");
//         IParsable* parser = factory.create(tokens[0]); // "Square"=> SquareParser
//         IShape* shape = dynamic_cast<IShape*>(parser->parse(tokens[1])); // "a=12" => Square(_a = 12)
//         shapes.push_back(shape);
//     }

//     for (auto& shape : shapes) { // Polymorphism
//         cout << shape->toString() << endl;
//     }
//     return 0;
// }