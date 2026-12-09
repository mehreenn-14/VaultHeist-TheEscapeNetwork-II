#pragma once

#include <string>
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "core/GraphAlgorithms.h"
#include "core/Results.h"
using namespace std;

// phase codes
const int PHASE_NUMBER = 0;
const int PHASE_BRIDGES = 1;
const int PHASE_CUTS = 2;

class Level5_1
{
private:
    LevelData* data;
    ScoreManager* scoreManager;

    int phase;
    int status;
    int vertexCount;
    int edgeCount;

    CutResult* cutResult;
    int eventsShown;

    bool* selectedEdge;
    bool* selectedVertex;
    bool lastSubmitWrong;
    string lastMessage;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const Level5_1& other);

public:
    Level5_1()
    {
        initializeEmpty();
    }

    Level5_1(LevelData* newData, ScoreManager* newScoreManager)
    {
        initializeEmpty();
        data = newData;
        scoreManager = newScoreManager;
    }

    Level5_1(const Level5_1& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    Level5_1& operator=(const Level5_1& other);
    ~Level5_1();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);

    void start();
    bool step();
    void run();
    void toggleEdge(int e);
    void toggleVertex(int v);
    int submit();
    int getStars() const;

    LevelData* getData() const;
    int getPhase() const;
    int getStatus() const;
    bool discShown(int v) const;
    bool lowShown(int v) const;
    int getDisc(int v) const;
    int getLow(int v) const;
    bool isEdgeSelected(int e) const;
    bool isVertexSelected(int v) const;
    bool isBridge(int e) const;
    bool isCutVertex(int v) const;
    int getEventsShown() const;
    int getEventCount() const;
    int getLastEventKind() const;
    int getLastEventVertex() const;
    bool wasLastWrong() const;
    string getLastMessage() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
};
