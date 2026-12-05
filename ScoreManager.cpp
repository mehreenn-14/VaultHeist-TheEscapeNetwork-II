#include "ScoreManager.h"
using namespace std;

void ScoreManager::initEmpty()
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

// Route heat capacity for Level 2.1 (non-negative route costs only; never for Level 2.2)
int ScoreManager::calculateRouteHeatCapacity(int optimalCost) const
{
    if (optimalCost < 0)
    {
        optimalCost = 0;
    }
    return ((3 * optimalCost + 1) / 2) + 2;
}

// Route star rating for Level 2.1 only (never for Level 2.2 with negative costs)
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
