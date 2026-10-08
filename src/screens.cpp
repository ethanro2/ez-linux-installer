#include "screens.h"


using namespace std;

screen::screen(std::string header, std::string body1, std::string body2, std::string footer, int screenIDnum) {
    screenContent content;
    content.header = header;
    content.body1 = body1;
    content.body2 = body2;
    content.footer = footer;
    screenID = screenIDnum;
    
}

screen::~screen() {
    //Destructor code here
}   

void screen::display(screenContent content) {
    cout << content.header << endl;
    cout << "--------------------------" << endl;
    cout << "   " << endl;
    cout << content.body1 << endl;
    if(content.body2 != ""){ 
        cout << "   " << endl;
        cout << content.body2 << endl;
    }
    if(content.footer != ""){
        cout << "   " << endl;
        cout << "--------------------------" << endl;
        cout << content.footer << endl;
    }
    cin >> userInput;
}

void screen::clearDisplay() {
    cout << "\033[2J\033[1;1H"; // ANSI escape code to clear terminal?
}

bool screen::getStatus() {
    return status;
}

void screen::setStatus(bool newStatus) {
    status = newStatus;
}




