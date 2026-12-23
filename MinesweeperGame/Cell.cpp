#include "Cell.hpp"

namespace Minesweeper
{
    Cell::Cell()
    {
        reset();
    }
    void Cell::reset()
    {
        hasMine = false;
        isRevealed = false;
        isFlagged = false;
        neighborMines = 0;
    }
    bool Cell::getHasMine() const
    {
        return hasMine;
    }
    void Cell::setHasMine(bool mine)
    {
        hasMine = mine;
    }
    bool Cell::getIsRevealed() const
    {
        return isRevealed;
    }
    void Cell::setIsRevealed(bool revealed)
    {
        isRevealed = revealed;
    }
    bool Cell::getIsFlagged() const
    {
        return isFlagged;
    }

    void Cell::setIsFlagged(bool flagged)
    {
        isFlagged = flagged; 
    }

    int Cell::getNeighborMines() const
    {
        return neighborMines; 
    }

    void Cell::setNeighborMines(int count)
    {
        neighborMines = count; 
    }
}