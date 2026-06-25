#include "AppDrawableObjectWall.h"

AppDrawableObjectWall::AppDrawableObjectWall(){
    this->setFillColor(100, 255, 51, 46);
}

AppDrawableObjectWall::AppDrawableObjectWall(int id) : AppDrawableObject(id){
    this->setFillColor(100, 255, 51, 46);
}

AppDrawableObjectWall::~AppDrawableObjectWall(){
}

void AppDrawableObjectWall::render(HDC* hdc){
    Gdiplus::Graphics graphics(*hdc);
    Gdiplus::Pen pen(*this->fillColor, 5);
    graphics.DrawLine(&pen, (int) this->startPoint.x, (int) this->startPoint.y, (int) this->endPoint.x, (int) this->endPoint.y);
}

void AppDrawableObjectWall::setIsHighlighted(bool i){
    if (i) this->setFillColor(100, 255, 51, 46);
    else this->setFillColor(100, 48, 51, 46);

    this->isObjectHighlighted = i;
}
