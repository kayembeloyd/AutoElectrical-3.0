#ifndef APPDRAWABLEOBJECTWALL_H
#define APPDRAWABLEOBJECTWALL_H

#include <AppDrawableObject.h>


class AppDrawableObjectWall : public AppDrawableObject
{
    public:
        AppDrawableObjectWall();
        AppDrawableObjectWall(int);
        virtual ~AppDrawableObjectWall();

        void render(HDC*);
        void setIsHighlighted(bool);
    protected:
    private:
};

#endif // APPDRAWABLEOBJECTWALL_H
