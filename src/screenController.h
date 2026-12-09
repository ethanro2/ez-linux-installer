#ifndef SCREENCONTROLLER_H
#define SCREENCONTROLLER_H

#include "screens.h"

struct allScreens {

    /*
    SCREEN DIRECTORY - Much of this was later changed to not require the screens system. The code has been left commented out in case it can still be used
    0 - Opening Screen
    1 - File Confirmation Screen (handled by native file picker)
    2 - Drive selection screen
    3 - File Writing Screen (handled by writeToDrive progress output)
    4 - Instructions to reboot (handled by the application workflow)
    5 - Opening new distro (not implemented; firmware restart only)
    6 - Thank you and uninstall screen (not implemented)

    Other
    7 - Error Screen (handled by console error messages)
    */

    screen openingScreen = screen("EZ LINUX INSTALLER", "Thank you for downloading the EZ Linux Installer. This program is designed to automate and simplify the process of switching to Linux from Windows.",
    "To begin, please type the number 1 to open the file selector and choose the ISO file (Linux Distro) that you would like to install. To exit, enter 2, or press the 'x'", 
    "Version 1.0 - To contribute or report issues, do so at the GitHub repo.", 0);

    // The native file picker and writeToDrive workflow replace this confirmation screen.
    // screen fileConfirmation = screen("EZ LINUX INSTALLER", "Confirm selection?", "Enter Y for yes, N for no.", "", 1);

    screen driveSelection = screen("EZ LINUX INSTALLER", "Please enter 1 to open drive selection screen.", "Note: It is reccomended you write the distro to an external drive. Writing to the internal drive (commonly listed as the C: drive) can lead to computer issues.", "", 2);

    // writeToDrive() provides direct progress output and error messages.
    // screen fileWriting = screen("EZ LINUX INSTALLER", "Writing ISO file to drive...", "Please do not close this window.", "", 3);

    // Firmware restart instructions are handled by the application workflow.
    // screen rebootInstruction = screen("EZ LINUX INSTALLER", "Please reboot your computer, this program will automatically access the bootloader and start your distro for installation.", "", "", 4);

    // This screen requires functionality that is not currently implemented.
    // screen openDistro = screen("Opening Linux distro...", "Please do not turn off your computer.", "Upon opening, follow the distro's insallation instructions to complete the process.", "", 5);

    // Not currently implemented.
    // screen uninstall = screen("EZ LINUX INSTALLER", "Thank you for using the EZ Linux Installer. As of now, this program is only available for Windows and cannot be used to switch OS from Linux.",
    //     "Uninstalling to free disk space...", "", 6);

    // Errors are reported directly by the Windows and application modules.
    // screen errorScreen = screen("EZ LINUX INSTALLER", "An error has occured. Please report this issue on the Github repo.", "Please close the program.", "", 7);
};


class screenController {
public:
    screenController(allScreens screens);
    ~screenController();

    void switchScreen(screen currScreen);
    void screenPath(int currScreen, std::string userInput);


private:
    screen screenArray[7];
    int currentScreen;

};

#endif