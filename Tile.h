//
// Created by Kian Hidalgo on 11/26/25.
//
#ifndef PROJECT3_MINESWEEPER_TILE_H
#define PROJECT3_MINESWEEPER_TILE_H

#include <vector>
using namespace std;

class Tile {
    public:
    Tile();

    //mark as mine
    void setMine(bool value = true);
    bool hasMine() const;
    //mark tile as revealed
    void setRevealed(bool value = true);
    bool isRevealed() const;
    //mark tile as flagged
    void setFlagged(bool value = true);
    bool isFlagged() const;
    //set num of adjacent mines
    void setAdjacentMines(int count);
    int getAdjacentMines() const;

    void addNeighbor(Tile* neighbor);
    const vector<Tile*>& getNeighbors() const;

    void computeAdjacentMines();
    bool revealRecursive();



    private:
    bool mine;
    bool revealed;
    bool flagged;
    int adjacentMines;
    vector<Tile*> neighbors;

};
#endif //PROJECT3_MINESWEEPER_TILE_H