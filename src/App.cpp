#include "App.h"

App::App(){
    this->appCommand.setActiveCommand(ByteCommands::modeSelecting);

    this->indicatorDrawable = new AppDrawableObjectIndicator(0);
    this->defaultDrawables.push_back((AppDrawableObject*) this->indicatorDrawable);
    this->indicatorDrawable->setCanRender(false);
    this->indicatorDrawable->setStartPoint(0, 0);
}

App::~App(){
}

void App::initializeWindow(HWND* hwnd){
    this->hwnd = hwnd;
}

void App::initializeHdcPs(HDC* hdc, PAINTSTRUCT* ps){
    this->hdc = hdc;
    this->ps = ps;
}

void App::initializeWindowSize(int width, int height){
    this->windowWidth = width;
    this->windowHeight = height;
}

void App::render(){
    *this->hdc = BeginPaint(*this->hwnd, this->ps);

    HDC hb = CreateCompatibleDC(*this->hdc);
    HBITMAP hBitmapBuffer = CreateCompatibleBitmap(*this->hdc, this->windowWidth, this->windowHeight);  // create memory bitmap for that off screen DC
    SelectObject(hb, hBitmapBuffer); // Select the created memory bitmap into the OFF screen DC

    Gdiplus::Graphics graphics(hb);

    // Draw white background
    // This erases everything (in virtual HDC!!!)
    Gdiplus::Color backgroundColor(255, 255, 255, 255);
    Gdiplus::SolidBrush backgroundBrush(backgroundColor);
    graphics.FillRectangle(&backgroundBrush, Gdiplus::Rect(0, 0, this->windowWidth, this->windowHeight));

    // Draw image
    if (this->appCommand.isImageEnabled()){
        Gdiplus::Bitmap myBitmap(L"C:\\Users\\Pavilion\\Documents\\AutoElectrical\\inputplan.jpg");
        graphics.DrawImage(&myBitmap, 0, 0);
    }

    // Draw the infoText
    std::string activeCommand = this->appCommand.getActiveCommandName();

    if ((this->appCommand.getActiveCommand() & ByteCommands::drawing) == ByteCommands::drawing ){
        if (this->appCommand.isOrthoModeActive()) activeCommand += " (Ortho Active)";
        else activeCommand += " (No Ortho)";
    }

    if (!this->appCommand.isImageEnabled())
        activeCommand += (" (Image Disabled)");

    int length = activeCommand.length();
    wstring wide_string = wstring(activeCommand.begin(), activeCommand.end());
    const wchar_t* result = wide_string.c_str();

    Font myFont(L"Arial", 16);
    PointF origin(0.0f, 0.0f);
    SolidBrush blackBrush(Color(255, 0, 0, 0));
    graphics.DrawString( result, length, &myFont, origin, &blackBrush);

    // Rendering
    for (int i = 0; i < this->drawableWalls.size(); i++)
        this->drawableWalls[i]->render(&hb);

    for (int i = 0; i < this->defaultDrawables.size(); i++)
        this->defaultDrawables[i]->render(&hb);

    // Clearing up things
    BitBlt(*this->hdc, 0, 0, this->windowWidth, this->windowHeight, hb, 0, 0, SRCCOPY);
    DeleteDC(hb); // Release the OFF screen DC
    DeleteObject (hBitmapBuffer); // Free the memory for bitmap
    EndPaint(*this->hwnd, this->ps);
}

// Events
void App::onMouseDown(LPARAM lParam){

    /// DRAWING WALLS MODE
    if (this->appCommand.getActiveCommand() == ByteCommands::modeDrawingWalls){
        if (!this->appCommand.isDrawingActive()){
            this->drawableWalls.push_back(new AppDrawableObjectWall(this->drawableWalls.size()));
            this->activeDrawable = this->drawableWalls[this->drawableWalls.size() - 1];

            this->activeDrawable->setStartPoint(LOWORD(lParam), HIWORD(lParam));
            this->activeDrawable->setEndPoint(LOWORD(lParam), HIWORD(lParam));
        }

        this->appCommand.setDrawingActive(!this->appCommand.isDrawingActive());
    }

    /// DRAWING WINDOWS MODE
    else if (this->appCommand.getActiveCommand() == ByteCommands::modeDrawingWindows){
        if (!this->appCommand.isDrawingActive()){
            this->drawableOpenings.push_back(new AppDrawableObjectOpening(this->drawableOpenings.size()));
            this->activeDrawable = this->drawableWalls[this->drawableWalls.size() - 1];

            this->activeDrawable->setStartPoint(LOWORD(lParam), HIWORD(lParam));
            this->activeDrawable->setEndPoint(LOWORD(lParam), HIWORD(lParam));
        }

        this->appCommand.setDrawingActive(!this->appCommand.isDrawingActive());
    }

    InvalidateRect(*this->hwnd, NULL, true);
}

void App::onMouseMove(LPARAM lParam){
    double xi = LOWORD(lParam);
    double yi = HIWORD(lParam);

    /// DRAWING WALLS MODE
    if (this->appCommand.getActiveCommand() == ByteCommands::modeDrawingWalls){
        for (int i = 0; i < this->drawableWalls.size(); i++){
            if (this->appCommand.isDrawingActive() && this->activeDrawable->getID() == this->drawableWalls[i]->getID())
                continue;

            if (AppCalculationEngine::isPointNearPoint(xi, yi, this->drawableWalls[i]->getStartPoint().x, this->drawableWalls[i]->getStartPoint().y, 5)){
                this->indicatorDrawable->setStartPoint(this->drawableWalls[i]->getStartPoint().x, this->drawableWalls[i]->getStartPoint().y);
                this->indicatorDrawable->setCanRender(true);
                break;
            }

            if (AppCalculationEngine::isPointNearPoint(xi, yi, this->drawableWalls[i]->getEndPoint().x, this->drawableWalls[i]->getEndPoint().y, 5)){
                this->indicatorDrawable->setStartPoint(this->drawableWalls[i]->getEndPoint().x, this->drawableWalls[i]->getEndPoint().y);
                this->indicatorDrawable->setCanRender(true);
                break;
            }

            double onLinePointX = 0, onLinePointY = 0;
            if (AppCalculationEngine::
                    isPointNearLine(xi, yi,
                                  this->drawableWalls[i]->getStartPoint().x, this->drawableWalls[i]->getStartPoint().y,
                                  this->drawableWalls[i]->getEndPoint().x, this->drawableWalls[i]->getEndPoint().y,
                                  5,
                                  &onLinePointX, &onLinePointY)){
                this->indicatorDrawable->setStartPoint(onLinePointX, onLinePointY);
                this->indicatorDrawable->setCanRender(true);
                break;
            }

            this->indicatorDrawable->setCanRender(false);
        }

        if (this->appCommand.isDrawingActive()){
            if (this->appCommand.isOrthoModeActive()){
                short direction = AppCalculationEngine::
                    calculateDrawingDirection(this->activeDrawable->getStartPoint().x,
                                              this->activeDrawable->getStartPoint().y,
                                              xi, yi);
                if (direction == 1){
                    this->activeDrawable->setEndPoint(this->activeDrawable->getStartPoint().x, yi);
                }else if (direction == 0) {
                    this->activeDrawable->setEndPoint(xi, this->activeDrawable->getStartPoint().y);
                }
            } else {
                this->activeDrawable->setEndPoint(xi, yi);
            }
        }
    }

    /// DRAWING WINDOWS MODE
    else if (this->appCommand.getActiveCommand() == ByteCommands::modeDrawingWindows){
        cout << "We are drawing windows" << endl;
    }

    /// SELECTING MODE
    else if (this->appCommand.getActiveCommand() == ByteCommands::modeSelecting){
        // Finding nearest walls
        for (int i = 0; i < this->drawableWalls.size(); i++){

            double onLinePointX = 0, onLinePointY = 0;

            if (AppCalculationEngine::isPointNearPoint(xi, yi, this->drawableWalls[i]->getStartPoint().x, this->drawableWalls[i]->getStartPoint().y, 5)
                    || AppCalculationEngine::isPointNearPoint(xi, yi, this->drawableWalls[i]->getEndPoint().x, this->drawableWalls[i]->getEndPoint().y, 5)
                    || AppCalculationEngine::
                        isPointNearLine(xi, yi,
                                  this->drawableWalls[i]->getStartPoint().x, this->drawableWalls[i]->getStartPoint().y,
                                  this->drawableWalls[i]->getEndPoint().x, this->drawableWalls[i]->getEndPoint().y,
                                  5,
                                  &onLinePointX, &onLinePointY)){

                this->drawableWalls[i]->setIsHighlighted(true);
                break;
            }

            this->drawableWalls[i]->setIsHighlighted(false);
        }
    }

    InvalidateRect(*this->hwnd, NULL, true);
}

void App::onKeyUp(WPARAM wParam){
    switch(wParam){
        case 'W':
            this->appCommand.setActiveCommand(ByteCommands::modeDrawingWalls);
            break;
        case 'O':
            this->appCommand.setActiveCommand(ByteCommands::modeDrawingWindows);
            break;
        case 'D':
            this->appCommand.setActiveCommand(ByteCommands::modeDrawingDoors);
            break;
        case 'P':
            if ((this->appCommand.getActiveCommand() & ByteCommands::drawing) == ByteCommands::drawing) {
                this->appCommand.setOrthoModeActive(!this->appCommand.isOrthoModeActive());
            }
            break;
        case 'C':
            this->appCommand.setActiveCommand(ByteCommands::modeDrawingLiveConnections);
            break;
        case 'V':
            this->appCommand.setActiveCommand(ByteCommands::modeDrawingFeederConnections);
            break;
        case 'L':
            this->appCommand.setActiveCommand(ByteCommands::modeInsertingLights);
            break;
        case 'N':
            this->appCommand.setActiveCommand(ByteCommands::modeInsertingNormalSockets);
            break;
        case 'E':
            this->appCommand.setActiveCommand(ByteCommands::modeInsertingCookerSockets);
            break;
        case 'Y':
            this->appCommand.setActiveCommand(ByteCommands::modeInsertingBoard);
            break;
        case 'U':
            this->appCommand.enableImage(!this->appCommand.isImageEnabled());
            break;
        case 'X':
            for (int i = 0; i < this->drawableWalls.size(); i++){
                if (this->drawableWalls[i]->isHighlighted()){
                    vector<AppDrawableObjectWall*>::iterator dwit;
                    dwit = this->drawableWalls.begin();

                    for (int j = 0; j < i; j++) dwit++;

                    this->drawableWalls.erase(dwit);

                    break;
                }
            }
            break;
        case 'S':
        case VK_ESCAPE:
            if (this->appCommand.isDrawingActive()){
                this->drawableWalls.pop_back();
                this->appCommand.setDrawingActive(!this->appCommand.isDrawingActive());
            } else
                this->appCommand.setActiveCommand(ByteCommands::modeSelecting);

            break;
        default:
            break;
    }

    InvalidateRect(*this->hwnd, NULL, true);
}
