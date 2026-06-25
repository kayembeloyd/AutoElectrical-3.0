#include "AppCalculationEngine.h"

short AppCalculationEngine::calculateDrawingDirection(double startX, double startY, double x, double y){
    double hd = x - (startX);
    double vd = y - (startY);

    float angle = (atan(((float) vd) / ((float)hd)) * 180 / 3.1415);

    if (angle < 0) angle *= -1;

    return angle >= 45;
}

bool AppCalculationEngine::isPointNearPoint(double x, double  y, double x1, double  y1, double radius){
    double term1square = pow((double)(x1 - x), 2);
    double term2square = pow((double)(y1 - y), 2);

    return (term1square + term2square) <= (radius * radius);
}

bool AppCalculationEngine::isPointNearLine(double x, double y,
                    double lx1, double ly1, double lx2, double ly2,
                    double radius,
                    double* pOnLineX, double* pOnLineY){

    // Calculating gradient
    double numerator = (ly2 - ly1);
    double denominator = (lx2 - lx1);

    double gradient = 0;
    bool gradientIsInfinity = false;

    if (denominator == 0) gradientIsInfinity = true;
    else gradient = numerator / denominator;

    if (gradientIsInfinity){
        if ((abs(lx1 - x) <= radius) && ((y >= min(ly1, ly2)) && (y <= max(ly1, ly2)))){
            *pOnLineX = lx1;
            *pOnLineY = y;

            return true;
        }
    }

    double yInterceptDifference = (gradient * (x - lx1)) + ly1 - y;

    if ((abs(yInterceptDifference) <= radius) && ((x >= min(lx1, lx2)) && (x <= max(lx1, lx2)))){
        double gradient1 = gradient;

        if (gradient1 == 0) {
            *pOnLineX = x;
            *pOnLineY = ly1;

            return true;
        }

        double gradient2 = 1 / (-1 * gradient1);

        *pOnLineX = ((gradient1 * lx1) - ly1 - (gradient2 * x) + y) / (gradient1 - gradient2);
        *pOnLineY = (gradient1 * (*pOnLineX - lx1)) + ly1;

        return true;
    }

    return false;
}
