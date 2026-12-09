#pragma once
#include <string>
#include "core/Graph.h"
#include "engine/ScoreManager.h"
#include "engine/LevelManager.h"
#include "core/Results.h"
using namespace std;

class TopoGame
{
public:
    TopoGame();
    TopoGame(const Graph& g);
    TopoGame(const TopoGame& other);
    TopoGame& operator=(const TopoGame& other);
    ~TopoGame();

    void setLevelData(LevelData* newRoundA, LevelData* newRoundB = nullptr);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    int getIndegree(int vertex) const;
    bool isPlaced(int vertex) const;
    bool isAvailable(int vertex) const;
    bool submitVertex(int vertex);
    bool claimImpossible();
    bool step();
    void run();

    int getRound() const;
    LevelData* getRoundAData() const;
    LevelData* getRoundBData() const;
    LevelData* getCurrentData() const;
    const Graph* getCurrentGraph() const;
    bool isRoundACompleted() const;
    bool isRoundBCompleted() const;
    const int* getRoundAOrder() const;
    int getRoundAOrderCount() const;

    int getPlacedCount() const;
    int getPlacedVertex(int position) const;
    int getLastWrongVertex() const;

    int getStatus() const;
    int getStars() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;
    string getLastMessage() const;

    bool isFinished() const;
    bool finish(string& reason);
    ScoreManager& getScore();

private:
    LevelData* dataRoundA;
    LevelData* dataRoundB;
    const Graph* graphPtr;
    ScoreManager ownedScore;
    ScoreManager* scoreManager;

    int round;
    int vertexCount;
    int* indegree;
    bool* placed;
    int* order;
    int placedCount;
    bool claimedImpossibleCorrectly;

    int* roundAOrder;
    int roundAOrderCount;
    bool roundACompleted;
    bool roundBCompleted;

    int status;
    int lastWrongVertex;
    string lastMessage;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const TopoGame& other);
    void beginRound(int newRound, const Graph* g);
    void advanceAfterRoundWin();
    void recordMistake();
};
