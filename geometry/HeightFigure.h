#ifndef _HEIGHT_FIGURE_H
#define _HEIGHT_FIGURE_H

class HeightFigure {
protected:
    int mWidth;
    int mHeight;
public:
    HeightFigure();
    HeightFigure(int, int);
    virtual ~HeightFigure();
    virtual float Area() = 0;
    // TODO 
}