#ifndef APPCOMMANDMODE_H
#define APPCOMMANDMODE_H

#include <windows.h>
#include <bitset>

namespace ByteCommands {
    typedef std::bitset<13> ByteCommandMode;

    const ByteCommandMode drawing                   = 0b0000000000001;
    const ByteCommandMode drawingWalls              = 0b0000000000010;
    const ByteCommandMode drawingWindows            = 0b0000000000100;
    const ByteCommandMode drawingDoors              = 0b0000000001000;
    const ByteCommandMode drawingConnections        = 0b0000000010000;
    const ByteCommandMode drawingConnectionsFeeder  = 0b0000000100000;
    const ByteCommandMode drawingConnectionsLive    = 0b0000001000000;
    const ByteCommandMode inserting                 = 0b0000010000000;
    const ByteCommandMode insertingLights           = 0b0000100000000;
    const ByteCommandMode insertingNormalSockets    = 0b0001000000000;
    const ByteCommandMode insertingCookerSockets    = 0b0010000000000;
    const ByteCommandMode insertingControlBoard     = 0b0100000000000;
    const ByteCommandMode selecting                 = 0b1000000000000;

    const ByteCommandMode modeDrawingWalls              = drawing | drawingWalls;
    const ByteCommandMode modeDrawingWindows            = drawing | drawingWindows;
    const ByteCommandMode modeDrawingDoors              = drawing | drawingDoors;
    const ByteCommandMode modeDrawingLiveConnections    = drawing | drawingConnections | drawingConnectionsLive;
    const ByteCommandMode modeDrawingFeederConnections  = drawing | drawingConnections | drawingConnectionsFeeder;
    const ByteCommandMode modeInsertingLights           = inserting | insertingLights;
    const ByteCommandMode modeInsertingNormalSockets    = inserting | insertingNormalSockets;
    const ByteCommandMode modeInsertingCookerSockets    = inserting | insertingCookerSockets;
    const ByteCommandMode modeInsertingSockets          = inserting | insertingNormalSockets | insertingCookerSockets;
    const ByteCommandMode modeInsertingBoard            = inserting | insertingControlBoard;
    const ByteCommandMode modeSelecting                 = selecting;
}

class AppCommandMode
{
    public:
        AppCommandMode();
        virtual ~AppCommandMode();

        void setActiveCommand(ByteCommands::ByteCommandMode commandMode);
        ByteCommands::ByteCommandMode getActiveCommand();
        std::string getActiveCommandName();

        bool isDrawingActive();
        void setDrawingActive(bool);
        bool isOrthoModeActive();
        void setOrthoModeActive(bool);
        void enableImage(bool);
        bool isImageEnabled();
    protected:

    private:
        ByteCommands::ByteCommandMode activeCommandMode;

        bool imageEnabled = true;
        bool drawingActive = false;
        bool orthoModeActive = true;
};

#endif // APPCOMMANDMODE_H
