#ifndef SCREENS_H
#define SCREENS_H

#include <string>
#include <vector>
#include <iostream>


class screen{
    public:
        screen(std::string header, std::string body1, std::string body2, std::string footer, int screenIDnum);
        ~screen();

        struct screenContent{
            std::string header;
            std::string body1;
            std::string body2; //In case main text content needs a second section
            std::string footer;
        };

        void display(screenContent content); 
        void clearDisplay(); 

        std::string userInput;
        bool getStatus();
        void setStatus(bool newStatus);


    private:
        std::string name;
        int screenID;
        bool status = false; // ONLY USED FOR SCREENS 3, 5, and possibly 6. These screens do not have user input to proceed
};

#endif






