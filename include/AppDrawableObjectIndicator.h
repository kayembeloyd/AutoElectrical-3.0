#ifndef APPDRAWABLEOBJECTINDICATOR_H
#define APPDRAWABLEOBJECTINDICATOR_H

#include <AppDrawableObject.h>


class AppDrawableObjectIndicator : public AppDrawableObject
{
    public:
        AppDrawableObjectIndicator();
        AppDrawableObjectIndicator(int id);
        virtual ~AppDrawableObjectIndicator();

        void render(HDC*);
    protected:

    private:
};

#endif // APPDRAWABLEOBJECTINDICATOR_H
