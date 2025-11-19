#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <fstream>
using namespace std;
class Point {
private:
    double x0;
    double y0;
public:
    Point(double x = 0, double y = 0);
    double distanceTo (const Point& other) const;
    void output() const;
};

Point::Point(double x, double y){
    this->x0 = x;
    this->y0 = y;
};

double Point::distanceTo (const Point& other) const {
    double x1 = (other.x0 - this->x0) * (other.x0 - this->x0);
    double y1 = (other.y0 - this->y0) * (other.y0 - this->y0);
    double dis = sqrt(x1 + y1);
    return dis;
}

void Point::output() const {
    cout << std::fixed << setprecision(2);
    cout << "(" << this->x0 << "," << this->y0 << ")" << endl;
}


class PointArray {
private:
    vector<Point> arr;
public:
    PointArray();
    void loadFromFile(const std::string& filename);
    Point findFarthestPoint(const Point& P) const;
    void output() const;
};

PointArray::PointArray(){}
void PointArray::loadFromFile(const std::string& filename){
    std::ifstream inFile(filename);
    string line;
    while(getline(inFile, line)){
        int pos = line.find(" ");
        double x1 = stod(line.substr(0,pos));
        double y1 = stod(line.substr(pos + 1));
        this->arr.push_back(Point(x1, y1));
    }
}

Point PointArray::findFarthestPoint(const Point& P) const {
    double max_dis = 0;
    Point result;
    for (const auto& pnt: this -> arr){
        double dis = P.distanceTo(pnt);
        if (dis > max_dis){
            max_dis = dis;
            result = pnt;
        } 
    }
    return result;
}

void PointArray::output() const {
    for (const auto& pnt: this->arr){
        pnt.output();
    }
}

#include "main.h"