#pragma once

#include <string>
#include "LevelManager.h"
#include "ScoreManager.h"
#include "GraphAlgorithms.h"
#include "level1_1.h"
using namespace std;

// Level 2.1 phase codes (plain const int, no enums)
const int PHASE_DIJKSTRA = 0;
const int PHASE_ROUTE = 1;

struct DijkstraRow
{
    int vertexCount;
    int* dist;
    int* previous;
    bool* changed;
    int settledVertex;
    string stepLabel;
    string message;

    DijkstraRow()
    {
        initEmpty();
    }

    DijkstraRow(const DijkstraRow& other)
    {
        initEmpty();
        copyFrom(other);
    }

    DijkstraRow& operator=(const DijkstraRow& other);
    ~DijkstraRow();

    void initEmpty();
    void clear();
    void copyFrom(const DijkstraRow& other);
    void allocate(int newVertexCount);
};

class Level2_1
{
private:
    LevelData* data;
    ScoreManager* scoreManager;

    int phase;
    int status;
    int vertexCount;
    int optimalCost;

    int* dist;
    int* previous;
    bool* inQ;

    int currentVertex;
    int routeCost;
    int* playerRoute;
    int routeLength;
    int routeCapacity;
    int* routeEdges;
    int routeEdgeCount;
    int routeEdgeCapacity;

    DijkstraRow* history;
    int historyCount;
    int historyCapacity;

    int lastWrongVertex;
    int lastSettledVertex;
    string lastMessage;

    void initEmpty();
    void clearArrays();
    void copyFrom(const Level2_1& other);
    void appendHistoryRow(const DijkstraRow& newRow);
    void appendRouteStep(int nextVertex, int edgeIndex);
    bool hasReachableInQ() const;
    int findMinInQVertex() const;
    bool findBestOutEdge(int fromV, int toV, int& outEdgeIdx, int& outWeight) const;
    string formatDistText(int d) const;

public:
    Level2_1()
    {
        initEmpty();
    }

    Level2_1(LevelData* newData, ScoreManager* newScoreManager)
    {
        initEmpty();
        data = newData;
        scoreManager = newScoreManager;
    }

    Level2_1(const Level2_1& other)
    {
        initEmpty();
        copyFrom(other);
    }

    Level2_1& operator=(const Level2_1& other);
    ~Level2_1();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    int pickVertex(int u);
    bool step();
    void run();
    void clearLastWrong();

    // Getters for GUI and tests
    LevelData* getData() const;
    int getPhase() const;
    int getStatus() const;
    int getStars() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;

    int getSource() const;
    int getTarget() const;
    int getOptimalCost() const;
    int getCurrentVertex() const;
    int getRouteCost() const;
    int getVertexCount() const;

    const int* getDistArray() const;
    const int* getPreviousArray() const;
    int getDist(int v) const;
    int getPrevious(int v) const;
    bool isInQ(int v) const;
    bool isSettled(int v) const;

    const int* getPlayerRoute() const;
    int getRouteLength() const;
    int getRouteEdgeCount() const;
    int getRouteEdge(int index) const;
    int getEdgeWalkOrder(int edgeIndex) const;

    int getHistoryCount() const;
    const DijkstraRow& getHistoryRow(int index) const;

    int getLastWrongVertex() const;
    int getLastSettledVertex() const;
    string getLastMessage() const;
};
