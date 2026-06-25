#ifndef APPCALCULATIONENGINE_H_INCLUDED
#define APPCALCULATIONENGINE_H_INCLUDED

#include <iostream>
#include <cmath>

using namespace std;

namespace AppCalculationEngine {
    extern short calculateDrawingDirection(double startX, double startY, double x, double y);

    extern bool isPointNearPoint(double x, double  y, double x1, double  y1, double radius);

    extern bool isPointNearLine(double x, double y,
                        double lx1, double ly1, double lx2, double ly2,
                        double radius,
                        double* pOnLineX, double* pOnLineY);
}


#endif // APPCALCULATIONENGINE_H_INCLUDED
