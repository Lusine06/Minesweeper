#include <iostream>
#include <random>
#include <utility>
#include "Board.hpp"

namespace Minesweeper
{
Board::Board(int rows, int cols, int mineCount)
{
    this->rows = rows;
    this->cols = cols;
    this->mineCount = mineCount;
    this->isFirstClick = true;
    this->xrayRow = -1;
    this->xrayCol = -1;
    grid.clear();
    grid.resize(rows, std::vector<Cell>(cols));
}

void Board::resetBoard(int newRows, int newCols, int newMineCount)
{
    this->rows = newRows;
    this->cols = newCols;
    this->mineCount = newMineCount;
    this->isFirstClick = true;
    this->xrayRow = -1;
    this->xrayCol = -1;

    grid.clear();
    grid.resize(rows, std::vector<Cell>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            grid[i][j].reset();
    }
}

void Board::placeMines(int firstClickRow, int firstClickCol)
{
    int minesPlaced = 0;

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> distRow(0, rows - 1);
    std::uniform_int_distribution<int> distCol(0, cols - 1);

    while (minesPlaced < mineCount)
    {
        int r = distRow(gen);
        int c = distCol(gen);

        if (r == firstClickRow && c == firstClickCol)
            continue;

        if (grid[r][c].getHasMine())
            continue;

        grid[r][c].setHasMine(true);
        minesPlaced++;
    }

    xrayRow = -1;
    xrayCol = -1;

    std::vector<std::pair<int, int>> candidates;
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (!grid[r][c].getHasMine() && !(r == firstClickRow && c == firstClickCol))
            {
                candidates.push_back({r, c});
            }
        }
    }

    if (!candidates.empty())
    {
        std::uniform_int_distribution<int> distCand(0, static_cast<int>(candidates.size()) - 1);
        int idx = distCand(gen);
        xrayRow = candidates[idx].first;
        xrayCol = candidates[idx].second;
    }
}

void Board::calculateNeighbors()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j].getHasMine())
                continue;

            int count = 0;

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (di == 0 && dj == 0)
                        continue;

                    int ni = i + di;
                    int nj = j + dj;

                    if (ni >= 0 && ni < rows && nj >= 0 && nj < cols)
                    {
                        if (grid[ni][nj].getHasMine())
                            count++;
                    }
                }
            }
            grid[i][j].setNeighborMines(count);
        }
    }
}

bool Board::openCell(int row, int col)
{
    if (isFirstClick)
    {
        placeMines(row, col);
        calculateNeighbors();
        isFirstClick = false;
    }

    if (grid[row][col].getIsRevealed() || grid[row][col].getIsFlagged())
    {
        return true;
    }

    if (grid[row][col].getHasMine())
    {
        return false;
    }

    grid[row][col].setIsRevealed(true);

    if (grid[row][col].getNeighborMines() == 0)
    {
        for (int di = -1; di <= 1; di++)
        {
            for (int dj = -1; dj <= 1; dj++)
            {
                int ni = row + di;
                int nj = col + dj;

                if (ni >= 0 && ni < rows && nj >= 0 && nj < cols)
                {
                    openCell(ni, nj);
                }
            }
        }
    }

    return true;
}

void Board::toggleFlag(int row, int col)
{
    if (grid[row][col].getIsRevealed())
        return;

    bool currentFlagState = grid[row][col].getIsFlagged();
    grid[row][col].setIsFlagged(!currentFlagState);
}

bool Board::checkWin() const
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            if (!grid[i][j].getHasMine() && !grid[i][j].getIsRevealed())
                return false;
    }
    return true;
}

int Board::getRevealedCount() const
{
    int count = 0;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (grid[i][j].getIsRevealed())
            {
                ++count;
            }
        }
    }
    return count;
}

int Board::getRemainingSafeCells() const
{
    int mines = getMineCount();
    int totalSafe = (rows * cols) - mines;
    return totalSafe - getRevealedCount();
}


bool Board::giveMineHint(int &outRow, int &outCol) const
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j].getHasMine() && !grid[i][j].getIsRevealed() && !grid[i][j].getIsFlagged())
            {
                outRow = i;
                outCol = j;
                return true;
            }
        }
    }
    return false;
}

bool Board::isXrayCell(int row, int col) const
{
    return row == xrayRow && col == xrayCol;
}

int Board::getRows() const
{
    return rows;
}

int Board::getCols() const
{
    return cols;
}

int Board::getMineCount() const
{
    return mineCount;
}

const Cell &Board::getCell(int row, int col) const
{
    return grid[row][col];
}
}