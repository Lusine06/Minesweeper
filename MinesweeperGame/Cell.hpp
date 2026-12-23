#pragma once

namespace Minesweeper {

class Cell {
private:
    bool hasMine;
    bool isRevealed;
    bool isFlagged;
    int neighborMines;

public:

    Cell();


    bool getHasMine() const;
    void setHasMine(bool mine);

    bool getIsRevealed() const;
    void setIsRevealed(bool revealed);

    bool getIsFlagged() const;
    void setIsFlagged(bool flagged);

    int getNeighborMines() const;
    void setNeighborMines(int count);


    void reset();
};

}