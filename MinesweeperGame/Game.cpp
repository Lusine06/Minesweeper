#include <iostream>
#include "Game.hpp"
#include "Board.hpp"

namespace Minesweeper
{

    Game::Game()
        : board(9, 9, 10), // Board default constr chuni dra hamar :
          status(GameStatus::Playing),
          currentDifficulty(Difficulty::Easy),
          timerStarted(false),
          hintsRemaining(1),
          moveCount(0),
          xrayTriggered(false)
    {
    }

    void Game::setDifficultyParameters(Difficulty difficulty, int &rows, int &cols, int &mines)
    {
        switch (difficulty)
        {
        case Difficulty::Easy:
            rows = 9;
            cols = 9;
            mines = 10;
            break;

        case Difficulty::Medium:
            rows = 16;
            cols = 16;
            mines = 40;
            break;
        case Difficulty::Hard:
            rows = 30;
            cols = 16;
            mines = 99;
            break;
        }
    }

    void Game::startNewGame(Difficulty difficulty)
    {
        currentDifficulty = difficulty;
        status = GameStatus::Playing;
        timerStarted = false;
        moveCount = 0;
        xrayTriggered = false;

        switch (difficulty)
        {
        case Difficulty::Easy:
            hintsRemaining = 1;
            break;

        case Difficulty::Medium:
            hintsRemaining = 2;
            break;
        case Difficulty::Hard:
            hintsRemaining = 3;
            break;
        }
        int rows = 9, cols = 9, mines = 10;

        setDifficultyParameters(difficulty, rows, cols, mines);
        board.resetBoard(rows, cols, mines);
    }

    bool Game::makeMove(int row, int col)
    {

        if (status != GameStatus::Playing || board.getCell(row, col).getIsFlagged())
            return false;

        if (!board.getCell(row, col).getIsRevealed())
        {
            moveCount++;
        }

        if (!timerStarted)
        {
            timerStarted = true;
            startTime = std::chrono::steady_clock::now();
        }


        bool wasXrayAlreadyRevealed = false;
        for (int i = 0; i < board.getRows(); ++i)
        {
            for (int j = 0; j < board.getCols(); ++j)
            {
                if (board.isXrayCell(i, j) && board.getCell(i, j).getIsRevealed())
                {
                    wasXrayAlreadyRevealed = true;
                    break;
                }
            }
            if (wasXrayAlreadyRevealed)
                break;
        }

        board.openCell(row, col);

        if (!wasXrayAlreadyRevealed && !xrayTriggered)
        {
            for (int i = 0; i < board.getRows(); ++i)
            {
                for (int j = 0; j < board.getCols(); ++j)
                {
                    if (board.isXrayCell(i, j) &&
                        board.getCell(i, j).getIsRevealed() &&
                        !board.getCell(i, j).getHasMine())
                    {
                        xrayTriggered = true;
                        break;
                    }
                }
                if (xrayTriggered)
                    break;
            }
        }


        if (board.getCell(row, col).getHasMine())
        {
            status = GameStatus::GameOver;
            endTime = std::chrono::steady_clock::now();
            return false;
        }


        if (board.checkWin())
        {
            status = GameStatus::Won;
            endTime = std::chrono::steady_clock::now();
        }

        return true;
    }
    void Game::flagCell(int row, int col)
    {
        if (status != GameStatus::Playing)
            return;


        if (board.getCell(row, col).getIsFlagged())
        {
            board.toggleFlag(row, col);
        }
        else
        {

            if (getRemainingFlagsCount() > 0)
            {
                board.toggleFlag(row, col);
            }

        }
    }
    bool Game::useHint(int &outRow, int &outCol)
    {

        if (status != GameStatus::Playing || hintsRemaining <= 0 || !timerStarted)
            return false;

        hintsRemaining--;

        return board.giveMineHint(outRow, outCol);
    }

    bool Game::isXrayTriggered() const
    {
        return xrayTriggered;
    }

    void Game::clearXrayTriggered()
    {
        xrayTriggered = false;
    }

    GameStatus Game::getStatus() const
    {
        return status;
    }
    Difficulty Game::getCurrentDifficulty() const
    {
        return currentDifficulty;
    }
    const Board &Game::getBoard() const
    {
        return board;
    }
    int Game::getElapsedTimeSeconds() const
    {
        if (!timerStarted)
            return 0;

        if (status == GameStatus::Won || status == GameStatus::GameOver)
        {
            return std::chrono::duration_cast<std::chrono::seconds>(endTime - startTime).count();
        }

        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
    }

    int Game::getRemainingFlagsCount() const
    {
        int flaggedCount = 0;
        for (int i = 0; i < board.getRows(); ++i)
        {
            for (int j = 0; j < board.getCols(); ++j)
            {
                if (board.getCell(i, j).getIsFlagged())
                {
                    flaggedCount++;
                }
            }
        }
        return board.getMineCount() - flaggedCount;
    }
    int Game::getHintsRemaining() const
    {
        return hintsRemaining;
    }
    int Game::getMoveCount() const
    {
        return moveCount;
    }
    int Game::getRemainingSafeCells() const
    {
        return board.getRemainingSafeCells();
    }
}
