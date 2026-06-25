#include "AppDrawableObjectIndicator.h"

AppDrawableObjectIndicator::AppDrawableObjectIndicator(){
}

AppDrawableObjectIndicator::AppDrawableObjectIndicator(int id) : AppDrawableObject(id){
}

AppDrawableObjectIndicator::~AppDrawableObjectIndicator(){
}

void AppDrawableObjectIndicator::render(HDC* hdc){
    if (!this->canRender()) return;

    Gdiplus::Graphics graphics(*hdc);
    Gdiplus::Color pixelColor(255, 0, 0, 0);
    Gdiplus::SolidBrush brush(pixelColor);
    graphics.FillRectangle(
                &brush,
                Gdiplus::Rect(this->getStartPoint().x - 7, this->getStartPoint().y - 7, 15, 15));
}
