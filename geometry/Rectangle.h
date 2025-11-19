#ifndef _RECTANGLE_H
#define _RECTANGLE_H

#include "HeightFigure.h"
class Rectangle: public HeightFigure{
private:
    int mWidth;
    int mHeight;
public:
    Rectangle();
    Rectangle(int, int);
    virtual ~Rectangle();
    virtual float Area();
}

#endif