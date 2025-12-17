

#ifndef PROJECT3_MINESWEEPER_LEADERBOARDWINDOW_H
#define PROJECT3_MINESWEEPER_LEADERBOARDWINDOW_H

#include <SFML/Graphics.hpp>

#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
using namespace std;

class LeaderboardWindow {
public:
    LeaderboardWindow(unsigned int rows, unsigned int cols,
        const string& winnerTime = "", const string& winnerName = "");

    void run();

private:
    void createWindow(unsigned int rows, unsigned int cols);

    bool loadLeaderboard();
    bool writeLeaderboard() const;
    void tryInsertNewScore();

    static int timeToSeconds(const string& timeMMSS);
    static string secondsToTimeString(int totalSeconds);


    void setupText();
    void processEvents();
    void centerText(sf::Text& text, float x, float y);
    void buildBodyString();

    sf::RenderWindow window;
    sf::Font font;
    sf::Text titleText;
    sf::Text bodyText;   //placeholder for leaderboard contents

    unsigned int rows = 16;
    unsigned int cols = 25;

    string leaderboardPath{"files/leaderboard.txt"};
    vector<pair<string, string>> leaderboardNames;

    int insertedIndex{-1};
    string newTime;
    string newName;
};




#endif //PROJECT3_MINESWEEPER_LEADERBOARDWINDOW_H