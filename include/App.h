#ifndef APP_H
#define APP_H

#include <windows.h>
#include <gdiplus.h>

#include <iostream>
#include <vector>
#include <cmath>

#include "AppCommandMode.h"
#include "AppDrawableObject.h"

#include "AppDrawableObjectWall.h"
#include "AppDrawableObjectSwitch.h"
#include "AppDrawableObjectOutlet.h"
#include "AppDrawableObjectOpening.h"
#include "AppDrawableObjectControlBoard.h"
#include "AppDrawableObjectConnection.h"
#include "AppDrawableObjectIndicator.h"

#include "../AppCalculationEngine.h"

class App
{
    public:
        App();
        virtual ~App();

        void initializeWindow(HWND*);
        void initializeHdcPs(HDC*, PAINTSTRUCT*);
        void initializeWindowSize(int, int);

        void render();

        // Events
        void onMouseDown(LPARAM);
        void onMouseMove(LPARAM);
        void onKeyUp(WPARAM);
    protected:

    private:
        HWND* hwnd;
        HDC* hdc;
        PAINTSTRUCT* ps;

        int windowHeight = 800;
        int windowWidth = 800;

        AppCommandMode appCommand;

        AppDrawableObject* activeDrawable; // Not Added into default drawables
        AppDrawableObjectIndicator* indicatorDrawable;

        vector<AppDrawableObject*> defaultDrawables;
        vector<AppDrawableObjectWall*> drawableWalls;
        vector<AppDrawableObjectSwitch*> drawableSwitches;
        vector<AppDrawableObjectOutlet*> drawableOutlets;
        vector<AppDrawableObjectOpening*> drawableOpenings;
        vector<AppDrawableObjectControlBoard*> drawableControlBoards;
        vector<AppDrawableObjectConnection*> drawableConnections;


};

#endif // APP_H
