#include "HeightFigure.h"
HeightFigure::HeightFigure(){
    mWidth = 0;
    mHeight = 0;
};
HeightFigure::HeightFigure(int w, int h){
    mWidth = w;
    mHeight = h;
};
virtual HeightFigure::~HeightFigure(){};