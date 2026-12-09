#pragma once
#include <string>
#include "core/Graph.h"
#include "engine/ScoreManager.h"
#include "engine/LevelManager.h"
#include "core/Results.h"
#include "core/GraphAlgorithms.h"
using namespace std;

class KruskalGame
{
public:
    static const int DEC_PENDING = 0;
    static const int DEC_ACCEPTED = 1;
    static const int DEC_REJECTED = 2;

    KruskalGame();
    KruskalGame(const Graph& g);
    KruskalGame(const KruskalGame& other);
    KruskalGame& operator=(const KruskalGame& other);
    ~KruskalGame();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    bool submitDecision(bool accept);
    bool step();
    void run();

    LevelData* getData() const;
    const Graph* getGraph() const;
    int getSortedEdgeCount() const;
    int getSortedEdgeId(int position) const;
    Edge getSortedEdge(int position) const;
    int getEdgeDecision(int position) const;
    int getCurrentPosition() const;
    int getCurrentEdgeId() const;

    int getComponentOf(int vertex);
    bool isEdgeAccepted(int edgeId) const;
    int getAcceptedCount() const;
    int getTotalWeight() const;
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

    Edge* sorted;
    int* edgeDecision;
    bool* accepted;
    int edgeTotal;
    int position;
    int acceptedCount;
    int totalWeight;
    int status;
    int lastWrongEdge;
    string lastMessage;
    UnionFind* uf;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const KruskalGame& other);
    void initFromGraph(const Graph* g, int maxHeat, int penalty);
    void recordMistake();
};
