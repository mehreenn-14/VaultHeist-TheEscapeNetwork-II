#pragma once

#include <string>
#include "core/Graph.h"
using namespace std;

// Question codes
const int Q_DEGREE = 0;
const int Q_NEIGHBOURS = 1;
const int Q_MATRIX = 2;
const int Q_CHOICE = 3;

// Level codes 
const int LEVEL_QUIZ = 0;
const int LEVEL_TRAVERSAL = 1;
const int LEVEL_DIJKSTRA = 2;
const int LEVEL_BELLMAN = 3;
const int LEVEL_KRUSKAL = 4;
const int LEVEL_PRIM = 5;
const int LEVEL_KAHN = 6;
const int LEVEL_BIPARTITE = 7;
const int LEVEL_CUTPOINTS = 8;
const int LEVEL_MAXFLOW = 9;

struct Question
{
    int type;
    int vertexA, row, col;
    string text;
    int expectedNumber;
    int* expectedSet;
    int expectedSetCount;
    string* options;
    int optionCount;
    int expectedOption;

    Question()
    {
        initializeEmpty();
    }

    Question(const Question& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    Question& operator=(const Question& other);
    ~Question();

    void initializeEmpty();
    void clear();
    void copyFrom(const Question& other);
    void setExpectedSet(const int* newSet, int newCount);
    void setOptions(const string* newOptions, int newCount);
};

class LevelData
{
private:
    string id, title, objective;
    int act;
    int maxHeat;
    int levelKind;
    int startVertex;
    bool showWeights;
    Graph* g;
    Question* questions;
    int qcount;

    // Traversal level expected outputs
    int* expectedBfsOrder;
    int expectedBfsOrderCount;
    int* expectedBfsParent;
    int expectedBfsParentCount;
    int* expectedDfsOrder;
    int expectedDfsOrderCount;
    int* expectedDfsParent;
    int expectedDfsParentCount;
    int* expectedComponentId;
    int expectedComponentIdCount;
    bool expectedHasCycle;
    int* expectedCycleEdges;
    int expectedCycleEdgesCount;

    // Shortest-path level fields (Levels 2.1 Dijkstra and 2.2 Bellman-Ford)
    int source;
    int target;
    int mistakePenalty;
    int* expectedDist;
    int expectedDistCount;
    int expectedOptimalCost;
    int* expectedOptimalPath;
    int expectedOptimalPathCount;
    bool expectedNegativeCycle;
    string trapFile;

    // Act 3 & 4 expected outputs (Kruskal, Prim, Kahn, Bipartite)
    int expectedMstWeight;
    int* expectedMstEdges;
    int expectedMstEdgesCount;
    int* expectedTopoOrder;
    int expectedTopoOrderCount;
    bool expectedHasDirectedCycle;
    bool expectedIsBipartite;
    int* expectedBipartiteColors;
    int expectedBipartiteColorsCount;

    // (Levels 5.1 and 5.2)
    int sink;
    int* expectedBridges;
    int expectedBridgesCount;
    int* expectedCutVertices;
    int expectedCutVerticesCount;
    int* expectedDisc;
    int expectedDiscCount;
    int* expectedLow;
    int expectedLowCount;
    int expectedMaxFlow;
    int expectedCutValue;
    int* expectedCutSet;
    int expectedCutSetCount;

    void initializeEmpty();
    void clear();
    void copyFrom(const LevelData& other);
    void copyIntArray(int*& dest, int& destCount, const int* src, int srcCount);

public:
    LevelData()
    {
        initializeEmpty();
    }

    LevelData(const LevelData& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    LevelData& operator=(const LevelData& other);
    ~LevelData();

    void setMeta(string newId, string newTitle, string newObjective, int newAct, int newMaxHeat);
    void setLevelKind(int newLevelKind);
    void setStartVertex(int newStartVertex);
    void setShowWeights(bool newShowWeights);
    void setGraph(Graph* newGraph);
    void allocateQuestions(int newCount);
    void setQuestion(int index, const Question& newQuestion);

    void setExpectedBfs(const int* newOrder, int newOrderCount, const int* newParent, int newParentCount);
    void setExpectedDfs(const int* newOrder, int newOrderCount, const int* newParent, int newParentCount);
    void setExpectedComponentId(const int* newCompId, int newCount);
    void setExpectedCycle(bool newHasCycle, const int* newCycleEdges, int newCycleEdgeCount);
    void setSource(int newSource);
    void setTarget(int newTarget);
    void setMistakePenalty(int newPenalty);
    void setExpectedDist(const int* newDist, int newCount);
    void setExpectedOptimalCost(int newCost);
    void setExpectedOptimalPath(const int* newPath, int newCount);
    void setExpectedNegativeCycle(bool newFlag);
    void setTrapFile(string newTrapFile);
    void setExpectedMst(int newWeight, const int* newEdges, int newCount);
    void setExpectedTopo(bool newHasCycle, const int* newOrder, int newCount);
    void setExpectedBipartite(bool newIsBipartite, const int* newColors, int newCount);
    void setStart(int newStart);
    void setSink(int newSink);
    void setExpectedBridges(const int* newBridges, int newCount);
    void setExpectedCutVertices(const int* newCuts, int newCount);
    void setExpectedDisc(const int* newDisc, int newCount);
    void setExpectedLow(const int* newLow, int newCount);
    void setExpectedMaxFlow(int newMaxFlow);
    void setExpectedCutValue(int newCutValue);
    void setExpectedCutSet(const int* newCutSet, int newCount);

    string getId() const;
    string getTitle() const;
    string getObjective() const;
    int getAct() const;
    int getMaxHeat() const;
    int getLevelKind() const;
    int getStartVertex() const;
    bool getShowWeights() const;
    Graph* getGraph() const;
    Question* getQuestions() const;
    const Question& getQuestion(int index) const;
    int getQuestionCount() const;

    const int* getExpectedBfsOrder() const;
    int getExpectedBfsOrderCount() const;
    const int* getExpectedBfsParent() const;
    int getExpectedBfsParentCount() const;
    const int* getExpectedDfsOrder() const;
    int getExpectedDfsOrderCount() const;
    const int* getExpectedDfsParent() const;
    int getExpectedDfsParentCount() const;
    const int* getExpectedComponentId() const;
    int getExpectedComponentIdCount() const;
    bool getExpectedHasCycle() const;
    const int* getExpectedCycleEdges() const;
    int getExpectedCycleEdgesCount() const;
    int getSource() const;
    int getTarget() const;
    int getMistakePenalty() const;
    const int* getExpectedDist() const;
    int getExpectedDistCount() const;
    int getExpectedOptimalCost() const;
    const int* getExpectedOptimalPath() const;
    int getExpectedOptimalPathCount() const;
    bool getExpectedNegativeCycle() const;
    string getTrapFile() const;
    int getExpectedMstWeight() const;
    const int* getExpectedMstEdges() const;
    int getExpectedMstEdgesCount() const;
    const int* getExpectedTopoOrder() const;
    int getExpectedTopoOrderCount() const;
    bool getExpectedHasDirectedCycle() const;
    bool getExpectedIsBipartite() const;
    const int* getExpectedBipartiteColors() const;
    int getExpectedBipartiteColorsCount() const;
    int getStart() const;
    int getSink() const;
    const int* getExpectedBridges() const;
    int getExpectedBridgesCount() const;
    const int* getExpectedCutVertices() const;
    int getExpectedCutVerticesCount() const;
    const int* getExpectedDisc() const;
    int getExpectedDiscCount() const;
    const int* getExpectedLow() const;
    int getExpectedLowCount() const;
    int getExpectedMaxFlow() const;
    int getExpectedCutValue() const;
    const int* getExpectedCutSet() const;
    int getExpectedCutSetCount() const;
};

class LevelManager
{
private:
    LevelData* currentLevel;

    void copyFrom(const LevelManager& other);

public:
    LevelManager()
    {
        currentLevel = nullptr;
    }

    LevelManager(const LevelManager& other)
    {
        currentLevel = nullptr;
        copyFrom(other);
    }

    LevelManager& operator=(const LevelManager& other);
    ~LevelManager();

    LevelData* loadLevel(string path);
    LevelData* getCurrentLevel() const;
    void unloadLevel();
};
