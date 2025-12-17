#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

#include "GameWindow.h"
using namespace std;
#include "WelcomeWindow.h"



int main() {
    //create and run the welcome screen
    WelcomeWindow welcome;
    string playerName = welcome.run(); //opens the name input window

    if (playerName.empty()) {
        cout << "No name entered. Exiting program." << endl;
        return 0;
    }

    GameWindow game(playerName);
    game.run();

    return 0;
}