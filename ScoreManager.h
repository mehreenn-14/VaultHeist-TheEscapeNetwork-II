#pragma once

#include <string>
using namespace std;

const int SCORE_LEVEL_COUNT = 10;

class ScoreManager
{
private:
    int heat;
    int maxHeat;
    int mistakes;
    bool helpUsed;

    int levelCount;
    bool* completed;
    int* bestStars;

    void initializeEmpty();
    void allocateSessionArrays();
    void clearMemory();
    void copyFrom(const ScoreManager& other);

public:
    ScoreManager()
    {
        initializeEmpty();
        allocateSessionArrays();
    }

    ScoreManager(const ScoreManager& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    ScoreManager& operator=(const ScoreManager& other);
    ~ScoreManager();

    void startAttempt(int newMaxHeat);
    void addMistake();
    void addMistake(int penalty);
    void addHeat(int amount);
    void markHelpUsed();
    bool isBudgetExhausted() const;
    int calculateStars(bool levelWon) const;
    int calculateRouteHeatCapacity(int optimalCost) const;
    int calculateRouteStars(int routeCost, int optimalCost, bool levelWon) const;

    void markLevelCompleted(int levelIndex, int stars);
    bool isLevelCompleted(int levelIndex) const;
    int getBestStars(int levelIndex) const;
    bool loadProgress(const string& filePath);
    bool saveProgress(const string& filePath) const;

    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;
};
