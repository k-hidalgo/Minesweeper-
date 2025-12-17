#include <SFML/Graphics.hpp>
#include "GameWindow.h"
#include "LeaderboardWindow.h"
#include <iostream>
#include <fstream>
#include <array>
#include <string>
#include <fstream>
#include <sstream>


using sf::Color;
using namespace std;

GameWindow::GameWindow(const std::string& name) :
    cols(0),
    rows(0),
    mineCount(0),
    playerName(name),
    gameOver(false),
    victory(false),
    debugMode(false),
    isPaused(false),
    timerRunning(true),
    accumulatedTimeSeconds(0)
{

    loadConfig();
    minesRemaining = static_cast<int>(mineCount);
    loadTexture();
    //create SFML window based on board
    unsigned int width = static_cast<unsigned int>(cols * tile_size);
    unsigned int height = static_cast<unsigned int>(rows * tile_size + 100);
    window.create(sf::VideoMode({width, height}), "MineSweeper Game",
        sf::Style::Close);

    createEmptyBoard();
    placeMinesRandomly();
    setupNeighborsAndCounts();
    gameClock.restart();
}

void GameWindow::run() {
    while (window.isOpen()) {
        processEvents();
        window.clear(sf::Color::White); //clear the window with white background
        drawBoard();
        drawMineCounter();
        drawTimer();
        drawResetButton();
        drawBottomButtons();
        window.display();
    }
}

void GameWindow::loadConfig() {
    ifstream config("files/config.cfg");
    if (!config.is_open()) {
        cerr << "Error: could not open config file" << endl;
        return;
    }
    config >> cols >> rows >> mineCount;
}

void GameWindow::createEmptyBoard() {
    board.clear();
    board.resize(rows, std::vector<Tile>(cols));
}

void GameWindow::placeMinesRandomly() {
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<unsigned int> distCols(0, cols - 1);
    uniform_int_distribution<unsigned int> distRows(0, rows - 1);

    unsigned int placed = 0; //count how many mines are placed

    while (placed < mineCount) {
        //random position on the board
        unsigned int col = distCols(gen);
        unsigned int row = distRows(gen);
        //only place mine if tile doesn't have one yet
        if (!board[row][col].hasMine()) {
            board[row][col].setMine(true);
            placed++;
        }
    }
}

void GameWindow::setupNeighborsAndCounts() {
    //for every tile link it to a neighbors
    for (unsigned int r = 0; r < rows; ++r) {
        for (unsigned int c = 0; c < cols; ++c) {
            //check all 8 possible neighbor offsets
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    if (dx == 0 && dy == 0) { //skip (0,0)
                        continue;
                    }
                    //neighbor coordinates
                    int nr = static_cast<int>(r) + dy;
                    int nc = static_cast<int>(c) + dx;
                    //only add neighbors inside board bounds
                    if (nr >= 0 && nr < static_cast<int>(rows) &&
                        nc >= 0 && nc < static_cast<int>(cols)) {
                        board[r][c].addNeighbor(&board[nr][nc]);
                    }
                }
            }
            //after neighbors are added, calculate adjacent mine count
            board[r][c].computeAdjacentMines();
        }
    }
}

void GameWindow::processEvents() {
    while (auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            int x = mousePressed->position.x;
            int y = mousePressed->position.y;

            //reset button
            if (isInsideResetButton(x, y)) {
                resetGame();
                return;
            }

            //leaderboard button
            if (mousePressed->button == sf::Mouse::Button::Left &&
                isInsideLeaderboardButton(x, y)) {
                openLeaderboardWindow(false);
                return;
            }

            if (mousePressed->button == sf::Mouse::Button::Left &&
                !gameOver && !victory &&
                isInsidePausePlayButton(x, y)) {

                if (isPaused) {
                    resumeGame();
                } else {
                    pauseGame();
                }
                return;
            }

            if (gameOver || victory || isPaused) {
                return;
            }

            if (mousePressed->button == sf::Mouse::Button::Left &&
                isInsideDebugButton(x, y)) {

                debugMode = !debugMode;
                return;
            }

            if (mousePressed->button == sf::Mouse::Button::Left) {
                handleClick(x, y, true);   // reveal
            } else if (mousePressed->button == sf::Mouse::Button::Right) {
                handleClick(x, y, false);  // flag/unflag
            }
        }
    }
}

void GameWindow::handleClick(int pixelX, int pixelY, bool leftClick) {
    //ignore clicks outside board area
    unsigned int gridX = 0;
    unsigned int gridY = 0;

    //convert pixel coords to grid coords
    if (!pixelToGrid(pixelX, pixelY, gridX, gridY)) {
        return;
    }

    Tile& tile = board[gridY][gridX];

    if (gameOver || victory) { //if game won/over ignore clicks
        return;
    }

    if (leftClick) {
        //left click, if it has a mine, game over
        if (tile.hasMine()) {
            tile.setRevealed(true);
            gameOver = true;
            revealAllMines();

            flagAllMines();
            minesRemaining = 0;
            if (timerRunning) {
                accumulatedTimeSeconds = getDisplayedTime();
                timerRunning = false;
            }
        } else {
            //reveal recursively
            tile.revealRecursive();
            //after revealing check if player won
            checkVictoryCondition();
        }

    } else {
        //right click, toggle flag on hidden tiles
        if (!tile.isRevealed()) {
            if (tile.isFlagged()) {
                tile.setFlagged(false);
                minesRemaining += 1;
            } else {
                tile.setFlagged(true);
                minesRemaining -= 1;
            }
        }
    }
}

bool GameWindow::pixelToGrid(int pixelX, int pixelY, unsigned int &gridX, unsigned int &gridY) {
    if (pixelY < 0 || pixelY >= static_cast<int>(rows * tile_size)) {
        return false;
    }

    if (pixelX < 0 || pixelX >= static_cast<int>(cols * tile_size)) {
        return false;
    }

    gridX = static_cast<unsigned int>(pixelX / tile_size);
    gridY = static_cast<unsigned int>(pixelY / tile_size);
    return true;
}

void GameWindow::checkVictoryCondition() {
    for (unsigned int r = 0; r < rows; ++r) {
        for (unsigned int c = 0; c < cols; ++c) {
            const Tile& tile = board[r][c];

            if (!tile.hasMine() && !tile.isRevealed()) {
                return;
            }
        }
    }
    victory = true;
    flagAllMines();
    minesRemaining = 0;
    if (timerRunning) {
        accumulatedTimeSeconds = getDisplayedTime();
        timerRunning = false;
    }
    openLeaderboardWindow(true);
}

void GameWindow::drawBoard() {
    sf::RectangleShape rect;
    rect.setSize({tile_size, tile_size});

    if (isPaused) {
        for (unsigned int r = 0; r < rows; ++r) {
            for (unsigned int c = 0; c < cols; ++c) {
                sf::Vector2f pos(c * tile_size, r * tile_size);

                sf::Sprite baseSprite(tileRevealedTexture);
                baseSprite.setPosition(pos);
                window.draw(baseSprite);
            }
        }
        return;
    }

    for (unsigned int r = 0; r < rows; ++r) {
        for (unsigned int c = 0; c < cols; ++c) {
            const Tile& tile = board[r][c];

            sf::Vector2f pos(c * tile_size, r * tile_size);

            sf::Sprite baseSprite( tile.isRevealed() ? tileRevealedTexture : tileHiddenTexture);
            baseSprite.setPosition(pos);
            window.draw(baseSprite);

            if (tile.isRevealed()) {
                if (tile.hasMine()) {
                    if (tile.isFlagged() && !gameOver) {
                        sf::Sprite flagSprite(flagTexture);
                        flagSprite.setPosition(pos);
                        window.draw(flagSprite);
                    }
                    sf::Sprite mineSprite(mineTexture);
                    mineSprite.setPosition(pos);
                    window.draw(mineSprite);
                }
                else {
                    int count = tile.getAdjacentMines();
                    if (count > 0 && count <= 8) {
                        sf::Sprite numberSprite(numberTextures[count - 1]);
                        numberSprite.setPosition(pos);
                        window.draw(numberSprite);
                    }
                }
            } else {
                if (tile.isFlagged() && !gameOver) {
                    sf::Sprite flagSprite(flagTexture);
                    flagSprite.setPosition(pos);
                    window.draw(flagSprite);
                }
            }

            if (debugMode && !gameOver && !victory && tile.hasMine() && !tile.isRevealed()) {
                sf::Sprite mineSprite(mineTexture);
                mineSprite.setPosition(pos);
                window.draw(mineSprite);
            }
        }
    }
}

void GameWindow::loadTexture() {
    if (!tileHiddenTexture.loadFromFile("files/images/tile_hidden.png")) {
        cerr << "Error loading tile_hidden.png" << endl;
    }
    if (!tileRevealedTexture.loadFromFile("files/images/tile_revealed.png")) {
        cerr << "Error loading tile_revealed.png" << endl;
    }
    if (!mineTexture.loadFromFile("files/images/mine.png")) {
        cerr << "Error loading mine.png" << endl;
    }
    if (!flagTexture.loadFromFile("files/images/flag.png")) {
        cerr << "Error loading flag.png" << endl;
    }

    for (int i = 1; i <= 8; ++i) {
        string filename = "files/images/number_" + to_string(i) + ".png";
        if (!numberTextures[i - 1].loadFromFile(filename)) {
            cerr << "Error loading number_" + to_string(i) + ".png" << endl;
        }
    }
    if (!digitsTexture.loadFromFile("files/images/digits.png")) {
        cerr << "Error loading digits.png" << endl;
    }
    if (!faceHappyTexture.loadFromFile("files/images/face_happy.png")) {
        cerr << "Error loading face_happy.png" << endl;
    }
    if (!faceLoseTexture.loadFromFile("files/images/face_lose.png")) {
        cerr << "Error loading face_lose.png" << endl;
    }
    if (!faceWinTexture.loadFromFile("files/images/face_win.png")) {
        cerr << "Error loading face_win.png" << endl;
    }
    if (!debugTexture.loadFromFile("files/images/debug.png")) {
        cerr << "Error loading debug.png" << endl;
    }
    if (!pauseTexture.loadFromFile("files/images/pause.png")) {
        cerr << "Error loading pause.png" << endl;
    }
    if (!playTexture.loadFromFile("files/images/play.png")) {
        cerr << "Error loading play.png" << endl;
    }
    if (!leaderboardTexture.loadFromFile("files/images/leaderboard.png")) {
        cerr << "Error loading leaderboard.png" << endl;
    }
}

void GameWindow::revealAllMines() {
    for (unsigned int r = 0; r < rows; ++r) {
        for (unsigned int c = 0; c < cols; ++c) {
            Tile& tile = board[r][c];
            if (tile.hasMine()) {
                tile.setRevealed(true);
            }
        }
    }
}

void GameWindow::flagAllMines() {
    for (unsigned int r = 0; r < rows; ++r) {
        for (unsigned int c = 0; c < cols; ++c) {
            Tile& tile = board[r][c];
            if (tile.hasMine()) {
                tile.setFlagged(true);
            }
        }
    }
}

void GameWindow::drawMineCounter() {
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f) + 16.0f;
    float digitsStartX = 33.0f;
    int value = minesRemaining;

    sf::Sprite digitsSprite(digitsTexture);
    if (value < 0) {
        float minusX = 12.0f;
        int minusIndex = 10;
        sf::IntRect rect(
            sf::Vector2i(minusIndex * 21, 0),
            sf::Vector2i(21, 32)
        );
        digitsSprite.setTextureRect(rect);
        digitsSprite.setPosition({minusX, uiY});
        window.draw(digitsSprite);
        value = -value;
    }

    std::vector<int> digits;
    if (value == 0) {
        digits.push_back(0);
    } else {
        while (value > 0) {
            digits.push_back(value % 10);
            value /= 10;
        }
        reverse(digits.begin(), digits.end());
    }
    float x = digitsStartX;
    for (int d : digits) {
        sf::IntRect rect(
            sf::Vector2i(d * 21, 0),
            sf::Vector2i(21, 32)
            );
        digitsSprite.setTextureRect(rect);
        digitsSprite.setPosition({x, uiY});
        window.draw(digitsSprite);
        x += 21.0f;
    }
}

void GameWindow::drawTimer() {
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f) + 16.0f;

    float boardWidth = static_cast<float>(cols * tile_size);

    float minutesX = boardWidth - 97.0f;
    float secondsX = boardWidth - 54.0f;

    int totalSeconds = getDisplayedTime();
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    auto drawTwoDigits = [&](int value, float startX) {
        if (value < 0) value = 0;
        if (value > 99) value = 99;

        int tens = value / 10;
        int ones = value % 10;

        sf::Sprite digitsSprite(digitsTexture);

        sf::IntRect rectTens(
            sf::Vector2i(tens * 21, 0),
            sf::Vector2i(21, 32)
        );
        digitsSprite.setTextureRect(rectTens);
        digitsSprite.setPosition({startX, uiY});
        window.draw(digitsSprite);

        sf::IntRect rectOnes(
            sf::Vector2i(ones * 21, 0),
            sf::Vector2i(21, 32)
        );
        digitsSprite.setTextureRect(rectOnes);
        digitsSprite.setPosition({startX + 21.0f, uiY});
        window.draw(digitsSprite);
    };

    drawTwoDigits(minutes, minutesX);
    drawTwoDigits(seconds, secondsX);
}

void GameWindow::drawResetButton() {
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f);
    float centerX = (static_cast<int>(cols) * tile_size) / 2.0f;
    const sf::Texture* faceTexture = &faceHappyTexture;

    if (gameOver) {
        faceTexture = &faceLoseTexture;
    } else if (victory) {
        faceTexture = &faceWinTexture;
    }

    sf::Vector2u texSize = faceTexture->getSize();
    sf::Vector2f faceSize(static_cast<float>(texSize.x),
                          static_cast<float>(texSize.y));

    sf::Sprite faceSprite(*faceTexture);
    faceSprite.setPosition({
        centerX - faceSize.x / 2.0f,
        uiY
    });

    window.draw(faceSprite);
}

bool GameWindow::isInsideResetButton(int pixelX, int pixelY) const {
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f);
    float centerX = (static_cast<int>(cols) * tile_size) / 2.0f;

    sf::Vector2u texSize = faceHappyTexture.getSize();
    sf::Vector2f faceSize(static_cast<float>(texSize.x),
        static_cast<float>(texSize.y));

    sf::Vector2f pos(centerX - faceSize.x / 2.0f,
        uiY);

    sf::FloatRect faceRect(pos, faceSize);

    return faceRect.contains(sf::Vector2f(static_cast<float>(pixelX), static_cast<float>(pixelY)));
}

void GameWindow::resetGame() {
    gameOver = false;
    victory = false;
    debugMode = false;
    isPaused = false;

    minesRemaining = static_cast<int>(mineCount);

    accumulatedTimeSeconds = 0;
    timerRunning = true;
    gameClock.restart();

    createEmptyBoard();
    placeMinesRandomly();
    setupNeighborsAndCounts();
}

int GameWindow::getDisplayedTime() const {
    int total = accumulatedTimeSeconds;
    if (timerRunning) {
        total += static_cast<int>(gameClock.getElapsedTime().asSeconds());
    }

    if (total < 0) {total = 0;}
    if (total > 5999) {total = 5999;}
    return total;
}

void GameWindow::pauseGame() {
    if (gameOver || victory || isPaused) {return; }
    accumulatedTimeSeconds = getDisplayedTime();
    timerRunning = false;
    isPaused = true;
}

void GameWindow::resumeGame() {
    if (gameOver || victory || !isPaused) {return; }
    isPaused = false;
    timerRunning = true;
    gameClock.restart();
}

void GameWindow::drawBottomButtons() {
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f);
    float boardWidth = static_cast<float>(cols * tile_size);

    float debugX = boardWidth - 304.0f;
    float pausePlayX = boardWidth - 240.0f;
    float leaderboardX = boardWidth - 176.0f;

    auto drawButtonAt = [&](const sf::Texture& tex, float x) {
        sf::Vector2u size = tex.getSize();
        float w = static_cast<float>(size.x);
        float h = static_cast<float>(size.y);

        sf::Sprite sprite(tex);

        sprite.setPosition({x, uiY});
        window.draw(sprite);
    };
    drawButtonAt(debugTexture, debugX);

    const sf::Texture& pauseTex = isPaused ? playTexture : pauseTexture;
    drawButtonAt(pauseTex, pausePlayX);

    drawButtonAt(leaderboardTexture, leaderboardX);
}

bool GameWindow::isInsideBottomButton(int pixelX, int pixelY,
    const sf::Texture& tex, float buttonX) const
{
    // Same Y as drawMineCounter / drawTimer / drawBottomButtons
    float uiY = 32.0f * (static_cast<float>(rows) + 0.5f);

    sf::Vector2u size = tex.getSize();
    sf::Vector2f buttonSize(static_cast<float>(size.x),
                            static_cast<float>(size.y));

    sf::Vector2f pos(buttonX, uiY);
    sf::FloatRect rect(pos, buttonSize);

    return rect.contains(sf::Vector2f(
        static_cast<float>(pixelX),
        static_cast<float>(pixelY)
    ));
}

bool GameWindow::isInsideDebugButton(int pixelX, int pixelY) const{
    float boardWidth = static_cast<float>(cols * tile_size);
    float debugX = boardWidth - 304.0f;
    return isInsideBottomButton(pixelX, pixelY, debugTexture, debugX);
}

bool GameWindow::isInsidePausePlayButton(int pixelX, int pixelY) const {
    float boardWidth = static_cast<float>(cols * tile_size);
    float pausePlayX = boardWidth - 240.0f;

    const sf::Texture& tex = isPaused ? playTexture : pauseTexture;
    return isInsideBottomButton(pixelX, pixelY, tex, pausePlayX);
}

bool GameWindow::isInsideLeaderboardButton(int pixelX, int pixelY) const{
    float boardWidth = static_cast<float>(cols * tile_size);
    float leaderboardX = boardWidth - 176.0f;
    return isInsideBottomButton(pixelX, pixelY, leaderboardTexture, leaderboardX);
}

void GameWindow::openLeaderboardWindow(bool fromVictory) {
    bool wasPaused = isPaused;
    bool wasTimerRunning = timerRunning;

    if (timerRunning) {
        accumulatedTimeSeconds = getDisplayedTime();
        timerRunning = false;
    }

    isPaused = true;

    window.clear(sf::Color::White);
    drawBoard();
    drawMineCounter();
    drawTimer();
    drawResetButton();
    drawBottomButtons();
    window.display();

    string winnerTime;
    string winnerName;

    if (fromVictory) {
        int totalSec = accumulatedTimeSeconds;
        int minutes = totalSec / 60;
        int seconds = totalSec % 60;

        std::ostringstream ss;
        if (minutes < 10) ss << '0';
        ss << minutes << ':';
        if (seconds < 10) ss << '0';
        ss << seconds;

        winnerTime = ss.str();
        winnerName = playerName;
    }

    LeaderboardWindow lbWindow(rows, cols, winnerTime, winnerName);
    lbWindow.run();

    while (auto event = window.pollEvent()) {}

    isPaused = wasPaused;
    timerRunning = wasTimerRunning;
    if (timerRunning) {
        gameClock.restart();
    }
}



