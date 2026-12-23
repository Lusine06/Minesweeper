#include "scoreManager.hpp"
#include <algorithm>

namespace Minesweeper
{

void ScoreManager::addRecord(const GameRecord& record)
{
    auto& list = recordsByDifficulty[record.difficulty];
    list.push_back(record);

    std::sort(list.begin(), list.end(), [](const GameRecord& a, const GameRecord& b) {

          if (a.won != b.won)
            return a.won > b.won;

        if (a.remainingSafeCells != b.remainingSafeCells)
            return a.remainingSafeCells < b.remainingSafeCells;

        if (a.timeSeconds != b.timeSeconds)
            return a.timeSeconds < b.timeSeconds;

        return a.moves < b.moves;
    });

    if (list.size() > MAX_RECORDS)
    {
        list.resize(MAX_RECORDS);
    }
}

const std::vector<GameRecord>& ScoreManager::getRecords(Difficulty difficulty) const
{
    static const std::vector<GameRecord> emptyRecords;
    auto it = recordsByDifficulty.find(difficulty);
    if (it == recordsByDifficulty.end())
    {
        return emptyRecords;
    }
    return it->second;
}

void ScoreManager::clear(Difficulty difficulty)
{
    recordsByDifficulty[difficulty].clear();
}

void ScoreManager::clearAll()
{
    recordsByDifficulty.clear();
}

}

