#pragma once

#include <vector>
#include "Game.hpp"
#include "scoreManager.hpp"

namespace Minesweeper
{

class GameSession
{
private:
    Game game;
    ScoreManager scoreManager;
    bool resultSaved = false;

    void saveResult();

public:
    GameSession() = default;

    void startNewGame(Difficulty difficulty);
    bool makeMove(int row, int col);
    void flagCell(int row, int col);

    bool useHint(int& outRow, int& outCol);
    void clearXrayTriggered();

    const Game& getGame() const;
    const std::vector<GameRecord>& getRecords(Difficulty difficulty) const;

    void clearRecords(Difficulty difficulty);
    void clearAllRecords();
};

}