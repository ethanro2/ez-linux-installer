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




    private:
        std::string name;
        int screenID;
};






