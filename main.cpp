#include <iostream>
#include "src/screens.h"
#include "src/fileSelector.h"
#include "src/screenController.h"

using namespace std;

int main() {
   screen testScreen("Test Header", "Test Body 1", "Enter text here Test: ", "", -1);
   testScreen.display(testScreen.screenContent);
   if (testScreen.userInput == "x") {
      testScreen.clearDisplay();
   }
   return 0;
}