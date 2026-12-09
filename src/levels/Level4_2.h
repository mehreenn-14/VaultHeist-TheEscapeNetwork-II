#pragma once
#include <string>
#include "core/Graph.h"
#include "engine/ScoreManager.h"
#include "engine/LevelManager.h"
#include "core/Results.h"
using namespace std;

class BipartiteGame
{
public:
    BipartiteGame();
    BipartiteGame(const Graph& g);
    BipartiteGame(const BipartiteGame& other);
    BipartiteGame& operator=(const BipartiteGame& other);
    ~BipartiteGame();

    void setLevelData(LevelData* newRoundA, LevelData* newRoundB = nullptr);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    void toggleVertexColor(int vertex);
    void setColor(int vertex, int color);
    int getColor(int vertex) const;
    bool submitColoring(string& reason);
    bool claimNotBipartite();
    bool step();
    void run();

    int getRound() const;
    LevelData* getRoundAData() const;
    LevelData* getRoundBData() const;
    LevelData* getCurrentData() const;
    const Graph* getCurrentGraph() const;
    bool isRoundACompleted() const;
    bool isRoundBCompleted() const;
    const int* getRoundAColors() const;
    int getRoundAColorCount() const;

    int getColoredCount() const;
    int getConflictEdgeId() const;
    bool isEdgeConflict(int edgeIndex) const;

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
    int* color;
    bool solved;
    int conflictEdgeId;

    int* bfsQueue;
    int bfsFront;
    int bfsRear;

    int* roundAColors;
    int roundAColorCount;
    bool roundACompleted;
    bool roundBCompleted;

    int status;
    string lastMessage;

    void initializeEmpty();
    void clearArrays();
    void copyFrom(const BipartiteGame& other);
    void beginRound(int newRound, const Graph* g);
    void advanceAfterRoundWin();
    void recordMistake();
};
