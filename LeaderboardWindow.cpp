//
// Created by Kian Hidalgo on 11/28/25.
//

#include "LeaderboardWindow.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

LeaderboardWindow::LeaderboardWindow(unsigned int rows, unsigned int cols,
    const string& winnerTime, const string& winnerName)
    : titleText(font, "", 20),
      bodyText(font, "", 18),
      rows(rows),
      cols(cols),
newTime(winnerTime),
newName(winnerName)
{
    createWindow(rows, cols);

    if (!font.openFromFile("files/font.ttf")) {
        cerr << "Error loading font for leaderboard window." << endl;
    }
    loadLeaderboard();
    if (!newTime.empty() && !newName.empty()) {
        tryInsertNewScore();
        writeLeaderboard();
    }
    buildBodyString();
    setupText();
}

void LeaderboardWindow::createWindow(unsigned int rows, unsigned int cols) {
    unsigned int width  = static_cast<unsigned int>(cols * 16);
    unsigned int height = static_cast<unsigned int>(rows * 16 + 50);
    window.create(sf::VideoMode({width, height}), "Minesweeper", sf::Style::Close);
}

void LeaderboardWindow::setupText() {
    sf::Vector2u winSize = window.getSize();
    float centerX = winSize.x / 2.0f;
    float centerY = winSize.y / 2.0f;

    //leaderboard title
    titleText.setFont(font);
    titleText.setString("LEADERBOARD");
    titleText.setCharacterSize(20);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold | sf::Text::Underlined);

    centerText(titleText, centerX, centerY - 120.0f);

    //body text
    bodyText.setFont(font);
    bodyText.setCharacterSize(18);
    bodyText.setFillColor(sf::Color::White);
    bodyText.setStyle(sf::Text::Regular);

    centerText(bodyText, centerX, centerY + 20.0f);
}

void LeaderboardWindow::centerText(sf::Text& text, float x, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    float originX = bounds.position.x + bounds.size.x / 2.0f;
    float originY = bounds.position.y + bounds.size.y / 2.0f;

    text.setOrigin(sf::Vector2f(originX, originY));
    text.setPosition(sf::Vector2f(x, y));
}

void LeaderboardWindow::processEvents() {
    while (const optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

void LeaderboardWindow::run() {
    while (window.isOpen()) {
        processEvents();

        window.clear(sf::Color(0, 0, 255));

        window.draw(titleText);
        window.draw(bodyText);

        window.display();
    }
}

bool LeaderboardWindow::loadLeaderboard() {
    leaderboardNames.clear();

    ifstream inputFile(leaderboardPath);
    if (!inputFile.is_open()) {
        cerr << "Error loading leaderboard." << endl;
    }

    string line;
    while (getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }

        size_t commaPos = line.find(',');
        if (commaPos == string::npos) {
            continue;
        }

        string timePart = line.substr(0, commaPos);
        string namePart = line.substr(commaPos + 1);

        while (!namePart.empty() && (namePart.back() == '\r' || namePart.back() == ' ')) {
            namePart.pop_back();
        }
        leaderboardNames.emplace_back(timePart, namePart);
    }
    return true;
}

bool LeaderboardWindow::writeLeaderboard() const {
    ofstream outputFile(leaderboardPath, ios_base::trunc);
    if (!outputFile.is_open()) {
        cerr << "Error writing leaderboard." << endl;
        return false;
    }

    size_t limit = min<size_t>(5, leaderboardNames.size());
    for (size_t i = 0; i < limit; ++i) {
        outputFile << leaderboardNames[i].first << ',' << leaderboardNames[i].second << '\n';
    }
    return true;
}

int LeaderboardWindow::timeToSeconds(const string& timeMMSS) {
    size_t colonPos = timeMMSS.find(':');
    if (colonPos == string::npos) {
        return 0;
    }

    int minutes = 0;
    int seconds = 0;

    try {
        minutes = stoi(timeMMSS.substr(0, colonPos));
        seconds = stoi(timeMMSS.substr(colonPos + 1));
    } catch (...) {
        return 0;
    }

    if (minutes < 0) {minutes = 0;}
    if (seconds < 0) {seconds = 0;}
    if (seconds > 59) {seconds = 59;}
    return minutes * 60 + seconds;
}

string LeaderboardWindow::secondsToTimeString(int totalSeconds) {
    if (totalSeconds < 0) {
        totalSeconds = 0;
    }
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    ostringstream ss;

    if (minutes < 10) {ss << '0';}
    ss << minutes << ':';
    if (seconds < 10) {ss << '0';}
    ss << seconds;

    return ss.str();
}

void LeaderboardWindow::tryInsertNewScore() {
    int newSeconds = timeToSeconds(newTime);
    if (newSeconds <= 0) {
        return;
    }

    if (leaderboardNames.empty()) {
        leaderboardNames.emplace_back(newTime, newName);
        insertedIndex = 0;
    } else {
        sort(leaderboardNames.begin(), leaderboardNames.end(),
            [](const auto& a, const auto& b) {
                return timeToSeconds(a.first) < timeToSeconds(b.first);
            });

        auto it = leaderboardNames.begin();
        int index = 0;
        for (; it != leaderboardNames.end(); ++it) {
            if (timeToSeconds(newTime) < timeToSeconds(it->first)) {
                break;
            }
        }
        if (it == leaderboardNames.end() && leaderboardNames.size() >= 5) {
            insertedIndex = -1;
            return;
        }
        leaderboardNames.insert(it, make_pair(newTime, newName));
        insertedIndex = index;

        if (leaderboardNames.size() > 5) {
            leaderboardNames.resize(5);
        }
    }
}

void LeaderboardWindow::buildBodyString() {
    if (leaderboardNames.empty()) {
        bodyText.setString("No scores yet.");
        return;
    }

    ostringstream ss;
    for (size_t i = 0; i < leaderboardNames.size(); ++i) {
        int rank = static_cast<int>(i) + 1;

        ss << rank << ".\t" << leaderboardNames[i].first << "\t" << leaderboardNames[i].second;
        if (static_cast<int>(i) == insertedIndex) {
            ss << "*";
        }

        if (i + 1 < leaderboardNames.size()) {
            ss << "\n\n";
        }
    }
    bodyText.setString(ss.str());
}

