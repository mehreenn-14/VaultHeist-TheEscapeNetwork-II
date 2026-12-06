#include "ScoreManager.h"
#include <fstream>
using namespace std;

void ScoreManager::initializeEmpty()
{
    heat = 0;
    maxHeat = 3;
    mistakes = 0;
    helpUsed = false;
    levelCount = 0;
    completed = nullptr;
    bestStars = nullptr;
}

void ScoreManager::allocateSessionArrays()
{
    clearMemory();
    levelCount = SCORE_LEVEL_COUNT;
    completed = new bool[levelCount];
    bestStars = new int[levelCount];

    for (int i = 0; i < levelCount; i++)
    {
        completed[i] = false;
        bestStars[i] = 0;
    }
}

void ScoreManager::clearMemory()
{
    delete[] completed;
    completed = nullptr;

    delete[] bestStars;
    bestStars = nullptr;

    levelCount = 0;
}

void ScoreManager::copyFrom(const ScoreManager& other)
{
    heat = other.heat;
    maxHeat = other.maxHeat;
    mistakes = other.mistakes;
    helpUsed = other.helpUsed;

    if (other.levelCount > 0 && other.completed != nullptr && other.bestStars != nullptr)
    {
        levelCount = other.levelCount;
        completed = new bool[levelCount];
        bestStars = new int[levelCount];
        for (int i = 0; i < levelCount; i++)
        {
            completed[i] = other.completed[i];
            bestStars[i] = other.bestStars[i];
        }
    }
    else
    {
        allocateSessionArrays();
    }
}

ScoreManager& ScoreManager::operator=(const ScoreManager& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

ScoreManager::~ScoreManager()
{
    clearMemory();
}

void ScoreManager::startAttempt(int newMaxHeat)
{
    heat = 0;
    maxHeat = (newMaxHeat > 0) ? newMaxHeat : 1;
    mistakes = 0;
    helpUsed = false;
}

void ScoreManager::addMistake()
{
    addMistake(1);
}

void ScoreManager::addMistake(int penalty)
{
    mistakes++;
    if (penalty > 0)
    {
        heat += penalty;
    }
}

void ScoreManager::addHeat(int amount)
{
    if (amount > 0)
    {
        heat += amount;
    }
}

void ScoreManager::markHelpUsed()
{
    helpUsed = true;
}

bool ScoreManager::isBudgetExhausted() const
{
    return heat >= maxHeat;
}

// 3 stars for 0 mistakes, 2 for 1 mistake, 1 otherwise or if RUN used
int ScoreManager::calculateStars(bool levelWon) const
{
    if (!levelWon)
    {
        return 0;
    }
    if (helpUsed)
    {
        return 1;
    }
    if (mistakes == 0)
    {
        return 3;
    }
    if (mistakes == 1)
    {
        return 2;
    }
    return 1;
}

// level 2.1 heat limit based on optimal route cost
int ScoreManager::calculateRouteHeatCapacity(int optimalCost) const
{
    if (optimalCost < 0)
    {
        optimalCost = 0;
    }
    return ((3 * optimalCost + 1) / 2) + 2;
}

// level 2.1 stars based on route cost vs optimal and mistakes
int ScoreManager::calculateRouteStars(int routeCost, int optimalCost, bool levelWon) const
{
    if (!levelWon)
    {
        return 0;
    }
    if (helpUsed)
    {
        return 1;
    }
    if (routeCost == optimalCost && mistakes == 0)
    {
        return 3;
    }
    if (routeCost * 4 <= optimalCost * 5 && mistakes <= 1)
    {
        return 2;
    }
    return 1;
}

void ScoreManager::markLevelCompleted(int levelIndex, int stars)
{
    if (levelIndex < 0 || levelIndex >= levelCount || completed == nullptr || bestStars == nullptr)
    {
        return;
    }
    completed[levelIndex] = true;
    if (stars > bestStars[levelIndex])
    {
        bestStars[levelIndex] = stars;
    }
}

bool ScoreManager::isLevelCompleted(int levelIndex) const
{
    if (levelIndex < 0 || levelIndex >= levelCount || completed == nullptr)
    {
        return false;
    }
    return completed[levelIndex];
}

int ScoreManager::getBestStars(int levelIndex) const
{
    if (levelIndex < 0 || levelIndex >= levelCount || bestStars == nullptr)
    {
        return 0;
    }
    return bestStars[levelIndex];
}

// load saved level completions and stars from file
bool ScoreManager::loadProgress(const string& filePath)
{
    if (completed == nullptr || bestStars == nullptr || levelCount <= 0)
    {
        return false;
    }

    ifstream in(filePath);
    if (!in.is_open())
    {
        return false;
    }

    int idx = 0;
    int comp = 0;
    int stars = 0;
    while (in >> idx >> comp >> stars)
    {
        if (idx >= 0 && idx < levelCount)
        {
            if (stars < 0) stars = 0;
            if (stars > 3) stars = 3;
            completed[idx] = (comp != 0);
            bestStars[idx] = completed[idx] ? stars : 0;
        }
    }
    return true;
}

// save level completions and best stars to file
bool ScoreManager::saveProgress(const string& filePath) const
{
    if (completed == nullptr || bestStars == nullptr || levelCount <= 0)
    {
        return false;
    }

    ofstream out(filePath);
    if (!out.is_open())
    {
        return false;
    }

    for (int i = 0; i < levelCount; i++)
    {
        out << i << " " << (completed[i] ? 1 : 0) << " " << bestStars[i] << "\n";
    }
    return out.good();
}

int ScoreManager::getHeat() const
{
    return heat;
}

int ScoreManager::getMaxHeat() const
{
    return maxHeat;
}

int ScoreManager::getMistakes() const
{
    return mistakes;
}

bool ScoreManager::wasHelpUsed() const
{
    return helpUsed;
}
