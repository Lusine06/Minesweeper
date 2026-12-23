#pragma once

#include <map>
#include <vector>
#include "Game.hpp"

namespace Minesweeper
{

struct GameRecord
{
    Difficulty difficulty = Difficulty::Easy;
    bool won = false;
    int remainingSafeCells = 0;
    int moves = 0;
    int timeSeconds = 0;
};

class ScoreManager
{
private:
    static constexpr std::size_t MAX_RECORDS = 5;
    std::map<Difficulty, std::vector<GameRecord>> recordsByDifficulty;

public:
    void addRecord(const GameRecord& record);
    const std::vector<GameRecord>& getRecords(Difficulty difficulty) const;
    void clear(Difficulty difficulty);
    void clearAll();
};

}

