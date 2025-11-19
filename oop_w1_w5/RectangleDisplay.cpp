#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;
class Rectangle
{
private:
    int _width;
    int _height;

public:
    Rectangle();
    Rectangle(int width, int height);
    int getWidth() { return _width; };
    int getHeight() { return _height; };
    std::string toString();
};

Rectangle::Rectangle()
{
    _width = 0;
    _height = 0;
}
Rectangle::Rectangle(int width, int height)
{
    _width = width;
    _height = height;
}

std::string Rectangle::toString()
{
    return "Rectangle Width=" + std::to_string(_width) + ", Height=" + std::to_string(_height);
}

class RectangleProvider
{
public:
    static std::vector<Rectangle> getAll(); // Doc file lay du lieu
};

std::vector<Rectangle> RectangleProvider::getAll()
{
    std::vector<Rectangle> result;
    std::ifstream inFile("rectangle.inp");
    string line;
    string str_num_rectangle;
    getline(inFile, str_num_rectangle);
    int num_rectangle = stoi(str_num_rectangle);
    while (getline(inFile, line)){
        int pos = line.find(" ");
        int w = stoi(line.substr(0, pos));
        int h = stoi(line.substr(pos + 1));
        result.push_back(Rectangle(w,h));
    }    
    return result;
}
class SolidRectangleConverter
{
private:
    string symbol;

public:
    SolidRectangleConverter(string a);
    std::string convert(Rectangle info);
};
SolidRectangleConverter::SolidRectangleConverter(string a)
{
    this->symbol = a;
};
std::string SolidRectangleConverter::convert(Rectangle info)
{
    string result;
    int h = info.getWidth();
    int w = info.getHeight();
    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            result += symbol;
        }
        result += "\n";
    }
    return result;
}

class HollowRectangleConverter
{
private:
    string symbol;

public:
    HollowRectangleConverter(string a);
    std::string convert(Rectangle info);
};
HollowRectangleConverter::HollowRectangleConverter(string a)
{
    this->symbol = a;
};
std::string HollowRectangleConverter::convert(Rectangle info)
{
    string result;
    int h = info.getWidth();
    int w = info.getHeight();
    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            if ((i == 0) || (i == h - 1) || (j == 0) || j == (w - 1))
            {
                result += symbol;
            }
            else
            {
                result += " ";
            }
        }
        result += "\n";
    }
    return result;
}
#include "main.h"