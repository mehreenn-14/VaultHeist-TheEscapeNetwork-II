#pragma once
#include <string>
#include "core/Graph.h"
#include "engine/ScoreManager.h"
#include "engine/LevelManager.h"
#include "core/Results.h"
using namespace std;

class PrimGame
{
public:
    PrimGame();
    PrimGame(const Graph& g, int startVertex);
    PrimGame(const PrimGame& other);
    PrimGame& operator=(const PrimGame& other);
    ~PrimGame();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    bool isInTree(int vertex) const;
    bool isCandidate(int edgeId) const;
    bool submitEdge(int edgeId);
    bool step();
    void run();

    LevelData* getData() const;
    const Graph* getGraph() const;
    int getStartVertex() const;
    int getTreeSize() const;
    int getAcceptedCount() const;
    int getChosenEdge(int index) const;
    bool isEdgeChosen(int edgeId) const;
    int getTotalWeight() const;
    int getCheapestWeight() const;
    int getLastWrongEdge() const;

    int getStatus() const;
    int getStars() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;
    string getLastMessage() const;

    bool isFinished() const;
    bool finish(int referenceWeight, string& reason);
    ScoreManager& getScore();

private:
    LevelData* data;
    const Graph* graphPtr;
    ScoreManager ownedScore;
    ScoreManager* scoreManager;

    int startVertex;
    bool* inTree;
    int vertexCount;
    int* chosen;
    int chosenCount;
    int edgeTotal;
    int totalWeight;
    int treeSize;
    int status;
    int lastWrongEdge;
    string lastMessage;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const PrimGame& other);
    void initFromGraph(const Graph* g, int startV, int maxHeat, int penalty);
    void recordMistake();
    int cheapestCrossingWeight() const;
};
