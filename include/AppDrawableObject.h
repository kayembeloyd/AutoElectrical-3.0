#ifndef APPDRAWABLEOBJECT_H
#define APPDRAWABLEOBJECT_H

#include <iostream>
#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;
using namespace std;

class AppDrawableObject
{
    public:
        AppDrawableObject();
        AppDrawableObject(int);
        virtual ~AppDrawableObject();

        void setStartPoint(double, double);
        void setEndPoint(double, double);

        int getID();
        POINT getStartPoint();
        POINT getEndPoint();

        void setCanRender(bool);
        bool canRender();

        virtual void render(HDC*);
        virtual void setIsHighlighted(bool);
        bool isHighlighted();

        void setFillColor(int, int, int, int);
    protected:
        int id;
        POINT startPoint, endPoint;

        bool renderable = true;
        bool isObjectHighlighted = false;

        Gdiplus::Color* fillColor;
    private:


};

#endif // APPDRAWABLEOBJECT_H
