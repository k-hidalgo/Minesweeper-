//
// Created by Kian Hidalgo on 11/26/25.
//

#ifndef PROJECT3_MINESWEEPER_GAMEWINDOW_H
#define PROJECT3_MINESWEEPER_GAMEWINDOW_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <random>
#include <array>
#include "Tile.h"
using namespace std;

class GameWindow {
public:
    GameWindow(const string& playerName);
    void run();

private:
    sf::RenderWindow window;
    unsigned int cols;
    unsigned int rows;
    unsigned int mineCount;

    vector<vector<Tile>> board;
    string playerName;

    bool gameOver;
    bool victory;

    static constexpr float tile_size = 32.0f;

    void loadConfig();
    void createEmptyBoard();
    void placeMinesRandomly();
    void setupNeighborsAndCounts();
    void processEvents();
    void handleClick(int pixelX, int pixelY, bool leftClick);
    //converts window pixel coordn into board grid coordn
    bool pixelToGrid(int pixelX, int pixelY, unsigned int& gridX, unsigned int& gridY);
    void checkVictoryCondition();
    void drawBoard();

    sf::Texture tileHiddenTexture;
    sf::Texture tileRevealedTexture;
    sf::Texture mineTexture;
    sf::Texture flagTexture;

    void loadTexture();

    array<sf::Texture, 8> numberTextures;

    void revealAllMines();
    void flagAllMines();

    sf::Texture digitsTexture;
    int minesRemaining = 0;
    void drawMineCounter();

    sf::Clock gameClock;
    void drawTimer();

    sf::Texture faceHappyTexture;
    sf::Texture faceLoseTexture;
    sf::Texture faceWinTexture;

    void drawResetButton();
    void resetGame();
    bool isInsideResetButton(int pixelX, int pixelY) const;

    sf::Texture debugTexture;
    sf::Texture pauseTexture;
    sf::Texture playTexture;
    sf::Texture leaderboardTexture;

    bool debugMode;
    bool isPaused;
    bool timerRunning;


    int accumulatedTimeSeconds;

    bool isInsideBottomButton(int pixelX, int pixelY, const sf::Texture& tex, float buttonX) const;
    bool isInsideDebugButton(int pixelX, int pixelY) const;
    bool isInsidePausePlayButton(int pixelX, int pixelY) const;
    bool isInsideLeaderboardButton(int pixelX, int pixelY) const;
    int getDisplayedTime() const;

    void drawResestButton();
    void drawBottomButtons();

    void showLeaderboardWindow();
    void pauseGame();
    void resumeGame();

    void openLeaderboardWindow(bool fromVictory);
    bool isInsideLeaderboard(int pixelX, int pixelY) const;



};
#endif //PROJECT3_MINESWEEPER_GAMEWINDOW_H