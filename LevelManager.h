#pragma once

#include <string>
#include "Graph.h"
using namespace std;

// Question type codes (plain const int, no enums)
const int Q_DEGREE = 0;
const int Q_NEIGHBOURS = 1;
const int Q_MATRIX = 2;
const int Q_CHOICE = 3;

// Level kind codes (plain const int, no enums)
const int LEVEL_QUIZ = 0;
const int LEVEL_TRAVERSAL = 1;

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
        initEmpty();
    }

    Question(const Question& other)
    {
        initEmpty();
        copyFrom(other);
    }

    Question& operator=(const Question& other);
    ~Question();

    void initEmpty();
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

    // Traversal level expected outputs (dynamic arrays owned by LevelData)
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

    void initEmpty();
    void clear();
    void copyFrom(const LevelData& other);
    void copyIntArray(int*& dest, int& destCount, const int* src, int srcCount);

public:
    LevelData()
    {
        initEmpty();
    }

    LevelData(const LevelData& other)
    {
        initEmpty();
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
