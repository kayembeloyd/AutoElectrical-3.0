#include "AppDrawableObject.h"

AppDrawableObject::AppDrawableObject(){
}

AppDrawableObject::AppDrawableObject(int id){
    this->id = id;
    this->setStartPoint(0,0);
    this->setEndPoint(100,100);
    this->fillColor = new Gdiplus::Color(255, 0, 0, 255);
}

AppDrawableObject::~AppDrawableObject(){
}

void AppDrawableObject::setStartPoint(double xi, double yi){
    this->startPoint.x = xi;
    this->startPoint.y = yi;
}

void AppDrawableObject::setEndPoint(double xi, double yi){
    this->endPoint.x = xi;
    this->endPoint.y = yi;
}

void AppDrawableObject::render(HDC* hdc){
    Gdiplus::Graphics graphics(*hdc);
    Gdiplus::Pen pen(Color(255, 0, 0, 255), 5);
    graphics.DrawLine(&pen, (int) this->startPoint.x, (int) this->startPoint.y, (int) this->endPoint.x, (int) this->endPoint.y);
}

void AppDrawableObject::setFillColor(int a, int r, int g, int b){
    this->fillColor = new Gdiplus::Color(a, r, g, b);
}

void AppDrawableObject::setIsHighlighted(bool i){
    this->isObjectHighlighted = i;
}

bool AppDrawableObject::isHighlighted(){
    return this->isObjectHighlighted;
}

int AppDrawableObject::getID(){
    return this->id;
}

POINT AppDrawableObject::getStartPoint(){
    return this->startPoint;
}

POINT AppDrawableObject::getEndPoint(){
    return this->endPoint;
}


void AppDrawableObject::setCanRender(bool i){
    this->renderable = i;
}

bool AppDrawableObject::canRender(){
    return this->renderable;
}
