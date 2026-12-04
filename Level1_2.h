#pragma once

#include "LevelManager.h"
#include "ScoreManager.h"
#include "level1_1.h"
using namespace std;

// Level 1.2 phase codes (plain const int, no enums)
const int PHASE_BFS = 0;
const int PHASE_DFS = 1;
const int PHASE_COMPONENTS = 2;
const int PHASE_CYCLE = 3;

class Level1_2
{
private:
    LevelData* data;
    ScoreManager* scoreManager;

    int phase;
    int status;
    int vertexCapacity;

    // Active traversal state (dynamic arrays allocated with new[])
    bool* visited;
    int* parent;
    int* queue;
    int front;
    int rear;
    int* stack;
    int stackTop;
    int* playerOrder;
    int playerOrderCount;

    // Preserved completed BFS / DFS outputs for validation and ResultView
    int* completedBfsOrder;
    int completedBfsOrderCount;
    int* completedBfsParent;
    bool bfsCompleted;

    int* completedDfsOrder;
    int completedDfsOrderCount;
    int* completedDfsParent;
    bool dfsCompleted;

    // Connected components state
    int* refComponentId;
    bool* componentFound;
    int* componentFoundOrder;
    int totalComponents;
    int foundComponents;
    int* playerSelection;
    int selectionCount;

    // Cycle detection state
    int cycleStage;
    bool cycleAnswered;
    bool cycleAnswerYes;
    int acceptedCycleEdge;

    int lastWrongVertex;
    int lastWrongEdge;

    void initEmpty();
    void clearArrays();
    void copyFrom(const Level1_2& other);
    void recordMistake();
    void saveCompletedBfs();
    void saveCompletedDfs();
    void beginBfsPhase();
    void beginDfsPhase();
    void beginComponentsPhase();

public:
    Level1_2()
    {
        initEmpty();
    }

    Level1_2(LevelData* newData, ScoreManager* newScoreManager)
    {
        initEmpty();
        data = newData;
        scoreManager = newScoreManager;
    }

    Level1_2(const Level1_2& other)
    {
        initEmpty();
        copyFrom(other);
    }

    Level1_2& operator=(const Level1_2& other);
    ~Level1_2();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();

    int getExpectedNext();
    int pickVertex(int v);
    int submitComponent();
    int answerCycleQuestion(bool playerSaysYes);
    int pickEdge(int edgeIndex);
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
    int getStartVertex() const;
    int getCurrentVertex() const;

    int getQueueCount() const;
    int getQueueItem(int index) const;
    int getStackCount() const;
    int getStackItem(int index) const;
    bool isVisited(int v) const;
    bool isInFrontier(int v) const;

    int getPlayerOrderCount() const;
    int getPlayerOrderItem(int index) const;

    bool isBfsCompleted() const;
    const int* getCompletedBfsOrder() const;
    int getCompletedBfsOrderCount() const;
    const int* getCompletedBfsParent() const;

    bool isDfsCompleted() const;
    const int* getCompletedDfsOrder() const;
    int getCompletedDfsOrderCount() const;
    const int* getCompletedDfsParent() const;

    int getTotalComponentCount() const;
    int getFoundComponentCount() const;
    bool isComponentFound(int compId) const;
    int getVertexComponentId(int v) const;
    char getVertexFoundLetter(int v) const;

    int getSelectionCount() const;
    int getSelectedVertex(int index) const;
    bool isVertexSelected(int v) const;

    int getCycleStage() const;
    bool isCycleAnswered() const;
    bool getCycleAnswerYes() const;
    int getAcceptedCycleEdge() const;

    int getLastWrongVertex() const;
    int getLastWrongEdge() const;
};
