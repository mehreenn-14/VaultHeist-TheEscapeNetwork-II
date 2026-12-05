#pragma once

#include <string>
#include "LevelManager.h"
#include "ScoreManager.h"
#include "GraphAlgorithms.h"
#include "level1_1.h"
using namespace std;

// Level 2.2 stage codes (plain const int, no enums)
const int STAGE_PASSES = 0;
const int STAGE_QUESTION = 1;

// Per-edge visual feedback codes for Bellman-Ford passes
const int BF_EDGE_NONE = 0;
const int BF_EDGE_RELAXED = 1;
const int BF_EDGE_SKIPPED = 2;
const int BF_EDGE_WRONG = 3;

struct BellmanRow
{
    int vertexCount;
    int* dist;
    int* previous;
    bool* changed;
    int passNum;
    int edgeIdx;
    bool relaxed;
    string stepLabel;
    string message;

    BellmanRow()
    {
        initEmpty();
    }

    BellmanRow(const BellmanRow& other)
    {
        initEmpty();
        copyFrom(other);
    }

    BellmanRow& operator=(const BellmanRow& other);
    ~BellmanRow();

    void initEmpty();
    void clear();
    void copyFrom(const BellmanRow& other);
    void allocate(int newVertexCount);
};

class Level2_2
{
private:
    LevelData* dataRoundA;
    LevelData* dataRoundB;
    ScoreManager* scoreManager;

    int round;       // 0 = Round A, 1 = Round B
    int passNumber;  // 1..V (pass V is the final check pass)
    int totalPasses; // V
    int edgeIndex;   // 0..E-1
    int stage;
    int status;

    int vertexCount;
    int edgeCount;
    int* dist;
    int* previous;
    int* edgeFeedback;
    bool currentRoundHasNegCycle;
    bool checkPassRelaxedAny;

    // Preserved Round A final distances for ResultView
    int* roundAFinalDist;
    int* roundAFinalPrev;
    int roundAVertexCount;
    bool roundACompleted;
    bool roundBCompleted;

    BellmanRow* history;
    int historyCount;
    int historyCapacity;

    string lastMessage;

    void initEmpty();
    void clearArrays();
    void copyFrom(const Level2_2& other);
    void beginRound(int newRound);
    void clearPassFeedback();
    void appendHistoryRow(const BellmanRow& newRow);
    string formatDistText(int d) const;

public:
    Level2_2()
    {
        initEmpty();
    }

    Level2_2(LevelData* newRoundA, LevelData* newRoundB, ScoreManager* newScoreManager)
    {
        initEmpty();
        dataRoundA = newRoundA;
        dataRoundB = newRoundB;
        scoreManager = newScoreManager;
    }

    Level2_2(const Level2_2& other)
    {
        initEmpty();
        copyFrom(other);
    }

    Level2_2& operator=(const Level2_2& other);
    ~Level2_2();

    void setLevelData(LevelData* newRoundA, LevelData* newRoundB);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    bool shouldRelaxCurrentEdge() const;
    int decide(bool playerRelax);
    int answerNegativeCycle(bool playerSaysYes);
    bool step();
    void run();

    // Getters for GUI and tests
    LevelData* getRoundAData() const;
    LevelData* getRoundBData() const;
    LevelData* getCurrentData() const;
    Graph* getCurrentGraph() const;

    int getRound() const;
    int getPassNumber() const;
    int getTotalPasses() const;
    bool isFinalCheckPass() const;
    int getEdgeIndex() const;
    int getStage() const;
    int getStatus() const;

    int getStars() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getMistakes() const;
    bool wasHelpUsed() const;

    int getVertexCount() const;
    int getDist(int v) const;
    int getPrevious(int v) const;
    const int* getDistArray() const;
    const int* getPreviousArray() const;
    int getEdgeFeedback(int idx) const;

    bool isRoundACompleted() const;
    bool isRoundBCompleted() const;
    const int* getRoundAFinalDist() const;
    const int* getRoundAFinalPrev() const;
    int getRoundAVertexCount() const;
    bool getCurrentRoundRefNegCycle() const;

    int getHistoryCount() const;
    const BellmanRow& getHistoryRow(int index) const;
    string getLastMessage() const;
};
