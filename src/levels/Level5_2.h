#pragma once

#include <string>
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "core/GraphAlgorithms.h"
#include "core/Results.h"
using namespace std;

// stage codes
const int STAGE_PATH = 0;
const int STAGE_CUT = 1;

class Level5_2
{
private:
    LevelData* data;
    ScoreManager* scoreManager;

    int stage;
    int status;
    int vertexCount;
    int source;
    int sink;

    int** capacity;
    int** residual;
    int flowValue;

    int* playerPath;
    int pathLength;
    bool* side;

    string* augLogs;
    int augCount;
    int augCapacity;
    string lastMessage;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const Level5_2& other);
    void appendAugLog(string entry);
    int findShortestPath(int* outPath, int& outLen) const;
    void applyAugment(const int* path, int len);

public:
    Level5_2()
    {
        initializeEmpty();
    }

    Level5_2(LevelData* newData, ScoreManager* newScoreManager)
    {
        initializeEmpty();
        data = newData;
        scoreManager = newScoreManager;
    }

    Level5_2(const Level5_2& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    Level5_2& operator=(const Level5_2& other);
    ~Level5_2();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);

    void start();
    int clickDistrict(int v);
    int pushFlow();
    void clearPath();
    void toggleSide(int v);
    int submitCut();
    bool step();
    void run();
    int getStars() const;

    LevelData* getData() const;
    int getStage() const;
    int getStatus() const;
    int getSource() const;
    int getSink() const;
    int getVertexCount() const;
    int getFlowValue() const;
    int getCapacity(int u, int v) const;
    int getResidual(int u, int v) const;
    int getFlowOn(int u, int v) const;
    int getPathLength() const;
    int getPathVertex(int i) const;
    bool isInSide(int v) const;
    int getCurrentCutValue() const;
    int getAugCount() const;
    string getAugLog(int i) const;
    string getLastMessage() const;
    void fillFlowResult(FlowResult& outResult) const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;
};
