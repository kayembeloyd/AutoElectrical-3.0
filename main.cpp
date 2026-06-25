#include <tchar.h>
#include <windows.h>
#include <gdiplus.h>
#include <iostream>

#include "App.h"

using namespace std;
using namespace Gdiplus;

TCHAR szClassName[] = _T("AutoElectricalApp");

App* app;
HDC hdc;
PAINTSTRUCT ps;

const int WINDOWWIDTH = 800;
const int WINDOWHEIGHT = 800;

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);

int WINAPI WinMain(HINSTANCE hThisInstance, HINSTANCE hPrevInstance, LPSTR lpszArgument, int nCmdShow){
    // Initialize GDI+
    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    HWND hwnd;
    MSG messages;
    WNDCLASSEX wincl;

    wincl.hInstance = hThisInstance;
    wincl.lpszClassName = szClassName;
    wincl.lpfnWndProc = WindowProcedure;
    wincl.style = CS_DBLCLKS;
    wincl.cbSize = sizeof(WNDCLASSEX);
    wincl.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wincl.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    wincl.hCursor = LoadCursor(NULL, IDC_ARROW);
    wincl.lpszMenuName = NULL;
    wincl.cbClsExtra = 0;
    wincl.cbWndExtra = 0;
    wincl.hbrBackground = CreateSolidBrush(RGB(255, 255, 255)); /* White Brush */

    if (!RegisterClassEx(&wincl)){
        cout << "Failed to Register Class" << endl;
        return 0;
    }

    hwnd = CreateWindowEx(
        0,                        /* Extended possibilites for variation */
        szClassName,              /* Classname */
        _T("AutoElectrical App"), /* Title Text */
        WS_OVERLAPPEDWINDOW,      /* default window */
        CW_USEDEFAULT,            /* Windows decides the position */
        CW_USEDEFAULT,            /* where the window ends up on the screen */
        WINDOWWIDTH,                      /* The programs width */
        WINDOWHEIGHT,                      /* and height in pixels */
        HWND_DESKTOP,             /* The window is a child-window to desktop */
        NULL,                     /* No menu */
        hThisInstance,            /* Program Instance handler */
        NULL                      /* No Window Creation data */
    );

    app = new App();
    app->initializeWindow(&hwnd);
    app->initializeHdcPs(&hdc, &ps);
    app->initializeWindowSize(WINDOWWIDTH, WINDOWHEIGHT);

    ShowWindow(hwnd, nCmdShow);


    while (GetMessage(&messages, NULL, 0, 0)){
        TranslateMessage(&messages);
        DispatchMessage(&messages);
    }

    // GDI+ Shutdown
    GdiplusShutdown(gdiplusToken);
    return messages.wParam;
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam){
    switch (message){
        case WM_PAINT:
            app->render();
            break;
        case WM_ERASEBKGND:
            return true;
        case WM_LBUTTONDOWN:
            app->onMouseDown(lParam);
            break;
        case WM_MOUSEMOVE:
            app->onMouseMove(lParam);
            break;
        case WM_KEYUP:
            app->onKeyUp(wParam);
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }

    return 0;
}
