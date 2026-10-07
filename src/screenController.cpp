#include "screenController.h"

screenController::screenController(allScreens screens)
{
    for(int i = 0; i < 7; i++){
        allScreens[i] = screens.allScreens[i];
    }
    currentScreen = 0;
}
screenController::~screenController(); //Destructor code here

void screenController::switchScreen(screen currScreen)
{
    currScreen.clearDisplay();
    currentScreen++;
    screen nextScreen = allScreens[currentScreen];
    nextScreen.display(nextScreen.screenContent);
}
void screenController::screenPath(int currScreen, std::string userInput);