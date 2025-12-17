#ifndef PROJECT3_MINESWEEPER_WELCOMEWINDOW_H
#define PROJECT3_MINESWEEPER_WELCOMEWINDOW_H
#include <SFML/Graphics.hpp>
#pragma once


#include <string>
#include <optional>

using namespace std;

//for the welcome screen
class WelcomeWindow {
    public:
    WelcomeWindow(); //constructor
    string run();

    private:
    void loadConfig(); //helper to read config file for rows/col
    void createWindow(); //helper to create SMFL window
    void setupText(); //helper to set up all text in window
    void processEvents(); //process SMFL events in window
    void handleTextEntered(const sf::Event::TextEntered& textEvent); //handles input text
    void handleKeyPressed(const sf::Event::KeyPressed& keyEvent); //handles key press input
    void updateNameText();
    void centerText(sf::Text& text, float x, float y);

    sf::RenderWindow window;
    sf::Font font;
    sf::Text titleText;
    sf::Text promptText;
    sf::Text nameText;

    string name;

    int cols = 25;
    int rows = 16;
    int mines = 50;
};

#endif //PROJECT3_MINESWEEPER_WELCOMEWINDOW_H