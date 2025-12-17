//
// Created by Kian Hidalgo on 11/26/25.
//

#include "Tile.h"
using namespace std;

Tile::Tile()
: mine(false), revealed(false), flagged(false), adjacentMines(0){}

void Tile::setMine(bool value) { //store whether tile is a mine
    mine = value;
}
bool Tile::hasMine() const {
    return mine;
}
void Tile::setRevealed(bool value) {//store revealed/hidden state
    revealed = value;
}
bool Tile::isRevealed() const {
    return revealed;
}
void Tile::setFlagged(bool value) {//store flagged/unflagged
    flagged = value;
}
bool Tile::isFlagged() const {
    return flagged;
}
void Tile::setAdjacentMines(int count) { //set adjecent mine count
    adjacentMines = count;
}
int Tile::getAdjacentMines() const {
    return adjacentMines;
}

void Tile::addNeighbor(Tile *neighbor) {
    //only add non null neighbors
    if (neighbor != nullptr) {
        neighbors.push_back(neighbor);
    }
}

const vector<Tile*>& Tile::getNeighbors() const {
    return neighbors;
}

void Tile::computeAdjacentMines() {
    int count = 0;
    for (Tile* neighbor : neighbors) { //loop over neighbors and count how many have mines
        if (neighbor != nullptr && neighbor->hasMine()) {
            count++;
        }
    }
    adjacentMines = count; //final count
}

bool Tile::revealRecursive() {
    if (revealed || flagged) { //if revealed or flagged do nothing
        return false;
    }

    revealed = true; //reveal tile
    if (mine) {
        return true; //if tile has mine, stop
    }

    if (adjacentMines == 0) { //if no adjacent mines, reveal neighbors
        for (Tile* neighbor : neighbors) {
            if (neighbor != nullptr) {
                neighbor->revealRecursive();
            }
        }
    }
    return true; //tile was revealed for 1st time
}