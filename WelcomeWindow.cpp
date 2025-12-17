#include <SFML/Graphics.hpp>
#include "WelcomeWindow.h"
#include <iostream>
#include <fstream>
using namespace std;


WelcomeWindow::WelcomeWindow() :
    titleText(font, "", 24),
    promptText(font, "", 20),
    nameText(font, "|", 18) {

    loadConfig(); //load board with dimension (col x rows)
    createWindow(); //create SFML window with dimensions

    if (!font.openFromFile("files/font.ttf")) {
        cerr << "Error loading font." << endl;
    }
    setupText();
}


void WelcomeWindow::loadConfig() {
    ifstream config("files/config.cfg");
    if (config.is_open()) {
        config >> cols >> rows >> mines;
    }
}

void WelcomeWindow::createWindow() {
    unsigned int width = static_cast<unsigned int>(cols * 32);
    unsigned int height = static_cast<unsigned int>(rows * 32 + 100);
    window.create(sf::VideoMode({width, height}), "Minesweeper", sf::Style::Close);
}

void WelcomeWindow::setupText() {
    sf::Vector2u winSize = window.getSize(); //get current window size to help center text
    float centerX = winSize.x / 2.0f;
    float centerY = winSize.y / 2.0f;

    //main title
    titleText.setFont(font);
    titleText.setString("WELCOME TO MINESWEEPER!");
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    centerText(titleText, centerX, centerY - 150.0f);

    //enter prompt name text
    promptText.setFont(font);
    promptText.setString("Enter your name:");
    promptText.setCharacterSize(20);
    promptText.setFillColor(sf::Color::White);
    promptText.setStyle(sf::Text::Bold);
    centerText(promptText, centerX, centerY - 75.0f);

    //typed name text + cursor
    name = "";
    nameText.setFont(font);
    nameText.setCharacterSize(18);
    nameText.setFillColor(sf::Color::Yellow);
    nameText.setStyle(sf::Text::Bold);
    nameText.setString("|");
    centerText(nameText, centerX, centerY - 45.0f);
}

void WelcomeWindow::centerText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds(); // get bounding box of text
    float originX = bounds.position.x + bounds.size.x / 2.0f;
    float originY = bounds.position.y   + bounds.size.y / 2.0f;
    text.setOrigin(sf::Vector2f(originX, originY));
    text.setPosition(sf::Vector2f(x, y));
}

string WelcomeWindow::run() {
    while (window.isOpen()) {
        processEvents(); // handle keyboard/mouse/window events
        window.clear(sf::Color(0, 0, 255));// clear the window with blue background
        window.draw(titleText); // draw title
        window.draw(promptText); // draw prompt
        window.draw(nameText); // draw current name + cursor
        window.display(); // display the drawn frame
    }
    return name;
}

void WelcomeWindow::processEvents() {
    while (const optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            name.clear(); //no name -> close window
            window.close();
        }
        else if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
            handleKeyPressed(*keyEvent); //key pressed event
        }
        else if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
            handleTextEntered(*textEvent); // char typed event
        }
    }
}

void WelcomeWindow::handleTextEntered(const sf::Event::TextEntered &textEvent) {
    char32_t unicode = textEvent.unicode;
    if (unicode < 32 || unicode > 126) { //ignore non printable ASCII characters
        return;
    }
    char ch = static_cast<char>(unicode);
    if (!isalpha(static_cast<unsigned char>(ch))) {
        return;
    }
    if (name.size() >= 10) {
        return;
    }
    if (name.empty()) {
        ch = static_cast<char>(toupper(ch));
    } else {
        ch = static_cast<char>(tolower(ch));
    }
    name.push_back(ch);
    updateNameText();
}

void WelcomeWindow::handleKeyPressed(const sf::Event::KeyPressed &keyEvent) {
    //delete chars in name
    if (keyEvent.code == sf::Keyboard::Key::Backspace) {
        if (!name.empty()) {
            name.pop_back();

            if (name.size() == 1) {
                name[0] = toupper(name[0]);
            }
            updateNameText();
        }
    } // close window if there is at least one char
    else if (keyEvent.code == sf::Keyboard::Key::Enter) {
        if (!name.empty()) {
            window.close();
        }
    }
}

void WelcomeWindow::updateNameText() {
    nameText.setString(name + "|"); //but the | after current name

    //re-centers the text as you type
    sf::Vector2u winSize = window.getSize();
    float centerX = winSize.x / 2.0f;
    float centerY = winSize.y / 2.0f;
    centerText(nameText, centerX, centerY - 45.0f);
}


