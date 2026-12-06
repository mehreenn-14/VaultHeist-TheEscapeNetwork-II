#pragma once
#include <string>
#include "Graph.h"
#include "ScoreManager.h"
#include "LevelManager.h"
#include "Results.h"
#include "kruskalandunionfind.h"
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

    bool submitDecision(bool accept);    // true = player was right
    bool step();
    void run();

    LevelData* getData() const;
    const Graph* getGraph() const;
    int getSortedEdgeCount() const;
    int getSortedEdgeId(int position) const;
    Edge getSortedEdge(int position) const;
    int getEdgeDecision(int position) const;
    int getCurrentPosition() const;      // which sorted edge is being decided
    int getCurrentEdgeId() const;        // -1 when finished

    int getComponentOf(int vertex);      // Union-Find root (for the state panel)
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
    int* edgeDecision;      // DEC_PENDING / DEC_ACCEPTED / DEC_REJECTED per sorted slot
    bool* accepted;         // indexed by edge id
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

// ---------------- Level 3.2 : Prim ----------------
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
    bool isCandidate(int edgeId) const;          // crosses tree -> outside
    bool submitEdge(int edgeId);                 // must be the CHEAPEST crossing edge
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

    bool isFinished() const;                     // tree complete or nothing left to add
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
    int* chosen;            // accepted edge ids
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
    int cheapestCrossingWeight() const;          // -1 if no crossing edge
};

// ---------------- Level 4.1 : Kahn Topological Sort ----------------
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

    int getIndegree(int vertex) const;           // remaining unfinished prerequisites
    bool isPlaced(int vertex) const;
    bool isAvailable(int vertex) const;          // not placed and indegree 0
    bool submitVertex(int vertex);               // pick the next task
    bool claimImpossible();                      // "this graph has a cycle"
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

    int round;              // 0 = Round A (DAG), 1 = Round B (Cycle trap)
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

// ---------------- Level 4.2 : Bipartite Check ----------------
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

    void toggleVertexColor(int vertex);          // cycles -1 -> 0 -> 1 -> -1 (free)
    void setColor(int vertex, int color);        // 0 = Red, 1 = Blue, -1 = clear (free, no penalty)
    int getColor(int vertex) const;
    bool submitColoring(string& reason);        
    bool claimNotBipartite();                    // "no valid split exists"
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

    int round;              // 0 = Round A (Bipartite), 1 = Round B (Odd-cycle trap)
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
