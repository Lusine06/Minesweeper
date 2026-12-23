#pragma once

#include <vector>
#include "Cell.hpp"

namespace Minesweeper
{

    class Board
    {
    private:
        int rows;
        int cols;
        int mineCount;
        bool isFirstClick;
        int xrayRow = -1;
        int xrayCol = -1;

        std::vector<std::vector<Cell>> grid;


        void placeMines(int firstClickRow, int firstClickCol);
        void calculateNeighbors();

    public:

        Board(int rows, int cols, int mineCount);


        bool isXrayCell(int row, int col) const;
        void resetBoard(int newRows, int newCols, int newMineCount);


        bool openCell(int row, int col);


        void toggleFlag(int row, int col);


        bool checkWin() const;
        

        bool giveMineHint(int &outRow, int &outCol) const;

        int getRows() const;
        int getCols() const;
        int getMineCount() const;
        int getRevealedCount() const;
        int getRemainingSafeCells() const;
        const Cell &getCell(int row, int col) const;
    };

}