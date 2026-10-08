#include "screenController.h"
#include <string>
#include "windows/fileSelector.h"
#include "all.h"

screenController::screenController(allScreens screens)
{
    for(int i = 0; i < 7; i++){
        screenArray[i] = screens.allScreens[i]; //COME BACK AND FIX THIS
    }
    currentScreen = 0;
}

screenController::~screenController() //Destructor code here
{
}

void screenController::switchScreen(screen currScreen)
{
    currScreen.clearDisplay();
    currentScreen++;
    screen nextScreen = screenArray[currentScreen];
    nextScreen.display(nextScreen.screenContent); //COME BACK AND FIX THIS
}
void screenController::screenPath(int currScreen, std::string userInput)
{
    if(currScreen == 0 && userInput == "1"){
        filePath = openFilePicker();
        //EDIT FILE PICKER TO RETURN FILE PATH
        switchScreen(screenArray[currScreen]);
    }
    else if(currScreen == 0 && userInput == "2"){
        exit(0);
    }
    else if(currScreen == 1 && userInput == "Y" || userInput == "y"){
        switchScreen(screenArray[currentScreen]);
    }
    else if(currScreen == 1 && userInput == "N" || userInput == "n"){
        switchScreen(screenArray[0]);

    }
    else if(currScreen == 2 && userInput == "1"){
        drivePath = driveSelector();
        switchScreen(screenArray[currentScreen]);
    }
    else if(currScreen == 3){
        while(!screenArray[currScreen].getStatus()){
            continue;
        }
        switchScreen(screenArray[currentScreen]);
    }
    //ELIF NOT NECESSARY FOR SCREEN 4, user reboots computer.

    if(currScreen == 5){
        while(!screenArray[currScreen].getStatus()){
            continue;
        }
        switchScreen(screenArray[currentScreen]);
    }
    
}