#include "AppCommandMode.h"

AppCommandMode::AppCommandMode(){
}

AppCommandMode::~AppCommandMode(){
}

ByteCommands::ByteCommandMode AppCommandMode::getActiveCommand(){
    return this->activeCommandMode;
}

void AppCommandMode::setActiveCommand(ByteCommands::ByteCommandMode commandMode){
    this->activeCommandMode = commandMode;
}

std::string AppCommandMode::getActiveCommandName(){
    if (this->activeCommandMode == (ByteCommands::drawing | ByteCommands::drawingWalls)){
        return "Drawing Walls";
    } else if (this->activeCommandMode == (ByteCommands::drawing | ByteCommands::drawingWindows)){
        return "Drawing Windows";
    }else if (this->activeCommandMode == (ByteCommands::drawing | ByteCommands::drawingDoors)){
        return "Drawing Doors";
    }else if (this->activeCommandMode == (ByteCommands::drawing | ByteCommands::drawingConnections | ByteCommands::drawingConnectionsLive)){
        return "Drawing Live Connections";
    }else if (this->activeCommandMode == (ByteCommands::drawing | ByteCommands::drawingConnections | ByteCommands::drawingConnectionsFeeder)){
        return "Drawing Switch Wire Connections";
    }else if (this->activeCommandMode == (ByteCommands::inserting | ByteCommands::insertingLights)){
        return "Inserting Lights";
    }else if (this->activeCommandMode == (ByteCommands::inserting | ByteCommands::insertingNormalSockets)){
        return "Inserting Normal Sockets";
    }else if (this->activeCommandMode == (ByteCommands::inserting | ByteCommands::insertingCookerSockets)){
        return "Inserting Cooker Sockets";
    }else if (this->activeCommandMode == (ByteCommands::inserting | ByteCommands::insertingControlBoard)){
        return "Inserting Control boards";
    }else if (this->activeCommandMode == (ByteCommands::selecting)){
        return "Select Mode";
    }else {
        return "NO ACTIVE COMMAND";
    }
}

bool AppCommandMode::isDrawingActive(){
    return this->drawingActive;
}

void AppCommandMode::setDrawingActive(bool i){
    this->drawingActive = i;
}

bool AppCommandMode::isOrthoModeActive(){
    return this->orthoModeActive;
}

void AppCommandMode::setOrthoModeActive(bool i){
    this->orthoModeActive = i;
}

void AppCommandMode::enableImage(bool i){
    this->imageEnabled = i;
}

bool AppCommandMode::isImageEnabled(){
    return this->imageEnabled;
}
