#pragma once

#include "Board.hpp"
#include <chrono>

namespace Minesweeper
{

enum class Difficulty
{
    Easy,
    Medium,
    Hard
};

enum class GameStatus
{
    Playing,
    Won,
    GameOver
};

class Game
{
private:
    Board board;
    GameStatus status;
    Difficulty currentDifficulty;


    bool timerStarted;
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point endTime;


    int hintsRemaining;
    int moveCount;
    bool xrayTriggered;

    void setDifficultyParameters(Difficulty difficulty, int &rows, int &cols, int &mines);

public:
    Game();

    void startNewGame(Difficulty difficulty);
    bool makeMove(int row, int col);
    void flagCell(int row, int col);


    bool useHint(int &outRow, int &outCol);
    bool isXrayTriggered() const;
    void clearXrayTriggered();


    GameStatus getStatus() const;
    Difficulty getCurrentDifficulty() const;
    const Board &getBoard() const;
    int getElapsedTimeSeconds() const;
    int getRemainingFlagsCount() const;
    int getHintsRemaining() const;
    int getMoveCount() const;
    int getRemainingSafeCells() const;
};

}
