#include "Rectangle.h"


Rectangle::Rectangle(){}
Rectangle::Rectangle(int h ,int w): HeightFigure(h, w){}
virtual Rectangle::~Rectangle(){

}
virtual Rectangle::Area(){
    return mWidth*mHeight;
}