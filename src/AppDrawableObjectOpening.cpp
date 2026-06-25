#include "AppDrawableObjectOpening.h"

AppDrawableObjectOpening::AppDrawableObjectOpening(){
    this->setFillColor(100, 255, 51, 46);
}

AppDrawableObjectOpening::AppDrawableObjectOpening(int id) : AppDrawableObject(id) {
    this->setFillColor(100, 255, 51, 46);
}

AppDrawableObjectOpening::~AppDrawableObjectOpening(){
}
