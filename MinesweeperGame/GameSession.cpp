#include "GameSession.hpp"

namespace Minesweeper
{

void GameSession::saveResult()
{
    if (resultSaved)
        return;

    GameRecord record;
    record.difficulty = game.getCurrentDifficulty();
    record.won = (game.getStatus() == GameStatus::Won);
    record.remainingSafeCells = game.getRemainingSafeCells();
    record.moves = game.getMoveCount();
    record.timeSeconds = game.getElapsedTimeSeconds();

    scoreManager.addRecord(record);
    resultSaved = true;
}

void GameSession::startNewGame(Difficulty difficulty)
{
    game.startNewGame(difficulty);
    resultSaved = false;
}

bool GameSession::makeMove(int row, int col)
{
    bool moved = game.makeMove(row, col);

    if (game.getStatus() != GameStatus::Playing)
    {
        saveResult();
    }

    return moved;
}

void GameSession::flagCell(int row, int col)
{
    game.flagCell(row, col);
}

bool GameSession::useHint(int& outRow, int& outCol)
{
    return game.useHint(outRow, outCol);
}

void GameSession::clearXrayTriggered()
{
    game.clearXrayTriggered();
}

const Game& GameSession::getGame() const
{
    return game;
}

const std::vector<GameRecord>& GameSession::getRecords(Difficulty difficulty) const
{
    return scoreManager.getRecords(difficulty);
}

void GameSession::clearRecords(Difficulty difficulty)
{
    scoreManager.clear(difficulty);
}

void GameSession::clearAllRecords()
{
    scoreManager.clearAll();
}

}
