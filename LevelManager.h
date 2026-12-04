#pragma once

#include <string>
#include "Graph.h"
using namespace std;

// Question type codes (plain const int, no enums)
const int Q_DEGREE = 0;
const int Q_NEIGHBOURS = 1;
const int Q_MATRIX = 2;
const int Q_CHOICE = 3;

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
    Graph* g;
    Question* questions;
    int qcount;

    void initEmpty();
    void clear();
    void copyFrom(const LevelData& other);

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
    void setGraph(Graph* newGraph);
    void allocateQuestions(int newCount);
    void setQuestion(int index, const Question& newQuestion);

    string getId() const;
    string getTitle() const;
    string getObjective() const;
    int getAct() const;
    int getMaxHeat() const;
    Graph* getGraph() const;
    Question* getQuestions() const;
    const Question& getQuestion(int index) const;
    int getQuestionCount() const;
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
