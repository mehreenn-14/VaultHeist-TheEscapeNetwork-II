#include "LevelManager.h"
#include "JsonReader.h"
#include <iostream>
using namespace std;

// ===================== Question =====================

void Question::initEmpty()
{
    type = Q_DEGREE;
    vertexA = -1;
    row = -1;
    col = -1;
    text = "";
    expectedNumber = 0;
    expectedSet = nullptr;
    expectedSetCount = 0;
    options = nullptr;
    optionCount = 0;
    expectedOption = -1;
}

void Question::clear()
{
    delete[] expectedSet;
    expectedSet = nullptr;
    expectedSetCount = 0;

    delete[] options;
    options = nullptr;
    optionCount = 0;
}

void Question::copyFrom(const Question& other)
{
    type = other.type;
    vertexA = other.vertexA;
    row = other.row;
    col = other.col;
    text = other.text;
    expectedNumber = other.expectedNumber;
    expectedOption = other.expectedOption;

    setExpectedSet(other.expectedSet, other.expectedSetCount);
    setOptions(other.options, other.optionCount);
}

Question& Question::operator=(const Question& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

Question::~Question()
{
    clear();
}

void Question::setExpectedSet(const int* newSet, int newCount)
{
    delete[] expectedSet;
    expectedSet = nullptr;
    expectedSetCount = 0;

    if (newSet != nullptr && newCount > 0)
    {
        expectedSetCount = newCount;
        expectedSet = new int[expectedSetCount];
        for (int i = 0; i < expectedSetCount; i++)
        {
            expectedSet[i] = newSet[i];
        }
    }
}

void Question::setOptions(const string* newOptions, int newCount)
{
    delete[] options;
    options = nullptr;
    optionCount = 0;

    if (newOptions != nullptr && newCount > 0)
    {
        optionCount = newCount;
        options = new string[optionCount];
        for (int i = 0; i < optionCount; i++)
        {
            options[i] = newOptions[i];
        }
    }
}

// ===================== LevelData =====================

void LevelData::initEmpty()
{
    id = "";
    title = "";
    objective = "";
    act = 1;
    maxHeat = 3;
    g = nullptr;
    questions = nullptr;
    qcount = 0;
}

void LevelData::clear()
{
    delete g;
    g = nullptr;

    delete[] questions;
    questions = nullptr;
    qcount = 0;
}

void LevelData::copyFrom(const LevelData& other)
{
    id = other.id;
    title = other.title;
    objective = other.objective;
    act = other.act;
    maxHeat = other.maxHeat;

    if (other.g != nullptr)
    {
        g = new Graph(*(other.g));
    }
    else
    {
        g = nullptr;
    }

    if (other.questions != nullptr && other.qcount > 0)
    {
        qcount = other.qcount;
        questions = new Question[qcount];
        for (int i = 0; i < qcount; i++)
        {
            questions[i] = other.questions[i];
        }
    }
    else
    {
        questions = nullptr;
        qcount = 0;
    }
}

LevelData& LevelData::operator=(const LevelData& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

LevelData::~LevelData()
{
    clear();
}

void LevelData::setMeta(string newId, string newTitle, string newObjective, int newAct, int newMaxHeat)
{
    id = newId;
    title = newTitle;
    objective = newObjective;
    act = newAct;
    maxHeat = newMaxHeat;
}

void LevelData::setGraph(Graph* newGraph)
{
    if (g == newGraph)
    {
        return;
    }
    delete g;
    g = newGraph;
}

void LevelData::allocateQuestions(int newCount)
{
    delete[] questions;
    questions = nullptr;
    qcount = 0;

    if (newCount > 0)
    {
        qcount = newCount;
        questions = new Question[qcount];
    }
}

void LevelData::setQuestion(int index, const Question& newQuestion)
{
    if (index < 0 || index >= qcount || questions == nullptr)
    {
        return;
    }
    questions[index] = newQuestion;
}

string LevelData::getId() const
{
    return id;
}

string LevelData::getTitle() const
{
    return title;
}

string LevelData::getObjective() const
{
    return objective;
}

int LevelData::getAct() const
{
    return act;
}

int LevelData::getMaxHeat() const
{
    return maxHeat;
}

Graph* LevelData::getGraph() const
{
    return g;
}

Question* LevelData::getQuestions() const
{
    return questions;
}

const Question& LevelData::getQuestion(int index) const
{
    return questions[index];
}

int LevelData::getQuestionCount() const
{
    return qcount;
}

// ===================== LevelManager =====================

void LevelManager::copyFrom(const LevelManager& other)
{
    if (other.currentLevel != nullptr)
    {
        currentLevel = new LevelData(*(other.currentLevel));
    }
    else
    {
        currentLevel = nullptr;
    }
}

LevelManager& LevelManager::operator=(const LevelManager& other)
{
    if (this == &other)
    {
        return *this;
    }
    unloadLevel();
    copyFrom(other);
    return *this;
}

LevelManager::~LevelManager()
{
    unloadLevel();
}

void LevelManager::unloadLevel()
{
    delete currentLevel;
    currentLevel = nullptr;
}

LevelData* LevelManager::getCurrentLevel() const
{
    return currentLevel;
}

LevelData* LevelManager::loadLevel(string path)
{
    unloadLevel();

    JsonReader reader;
    if (!reader.load(path))
    {
        return nullptr;
    }

    int fullEnd = reader.getLength();
    string levelId = "";
    string levelTitle = "";
    string levelObj = "";
    int levelAct = 1;
    int levelMaxHeat = 3;

    if (!reader.readString("id", 0, fullEnd, levelId) ||
        !reader.readString("title", 0, fullEnd, levelTitle) ||
        !reader.readString("objective", 0, fullEnd, levelObj) ||
        !reader.readInt("maxHeat", 0, fullEnd, levelMaxHeat))
    {
        cout << "LevelManager error: missing top-level metadata in " << path << endl;
        return nullptr;
    }
    reader.readInt("act", 0, fullEnd, levelAct);

    // Locate vertices, edges, and questions arrays
    int vBegin = 0, vEnd = 0;
    int eBegin = 0, eEnd = 0;
    int qBegin = 0, qEnd = 0;
    if (!reader.getArrayRange("vertices", 0, fullEnd, vBegin, vEnd) ||
        !reader.getArrayRange("edges", 0, fullEnd, eBegin, eEnd) ||
        !reader.getArrayRange("questions", 0, fullEnd, qBegin, qEnd))
    {
        cout << "LevelManager error: missing vertices, edges, or questions array in " << path << endl;
        return nullptr;
    }

    int vCount = reader.countObjects(vBegin, vEnd);
    int eCount = reader.countObjects(eBegin, eEnd);
    int qCount = reader.countObjects(qBegin, qEnd);
    if (vCount <= 0 || eCount < 0 || qCount <= 0)
    {
        cout << "LevelManager error: invalid object counts in " << path << endl;
        return nullptr;
    }

    LevelData* level = new LevelData();
    level->setMeta(levelId, levelTitle, levelObj, levelAct, levelMaxHeat);

    Graph* graph = new Graph(vCount, eCount);
    level->setGraph(graph);

    // Fill vertices
    int pos = vBegin + 1;
    int objBegin = 0;
    int objEnd = 0;
    int loadedVerts = 0;
    while (reader.nextObject(pos, vEnd, objBegin, objEnd))
    {
        int vid = -1;
        string vlabel = "";
        float vx = 0.0f;
        float vy = 0.0f;
        if (!reader.readInt("id", objBegin, objEnd, vid) ||
            !reader.readString("label", objBegin, objEnd, vlabel) ||
            !reader.readFloat("x", objBegin, objEnd, vx) ||
            !reader.readFloat("y", objBegin, objEnd, vy))
        {
            cout << "LevelManager error: malformed vertex entry in " << path << endl;
            delete level;
            return nullptr;
        }
        if (vid < 0 || vid >= vCount)
        {
            cout << "LevelManager error: vertex id out of range in " << path << endl;
            delete level;
            return nullptr;
        }
        graph->addVertex(vid, vlabel, vx, vy);
        loadedVerts++;
    }
    if (loadedVerts != vCount)
    {
        cout << "LevelManager error: vertex count mismatch in " << path << endl;
        delete level;
        return nullptr;
    }

    // Fill edges
    pos = eBegin + 1;
    int loadedEdges = 0;
    while (reader.nextObject(pos, eEnd, objBegin, objEnd))
    {
        int from = -1;
        int to = -1;
        int weight = 1;
        int capacity = 0;
        bool directed = false;
        if (!reader.readInt("from", objBegin, objEnd, from) ||
            !reader.readInt("to", objBegin, objEnd, to) ||
            !reader.readInt("weight", objBegin, objEnd, weight) ||
            !reader.readBool("directed", objBegin, objEnd, directed))
        {
            cout << "LevelManager error: malformed edge entry in " << path << endl;
            delete level;
            return nullptr;
        }
        reader.readInt("capacity", objBegin, objEnd, capacity);
        if (!graph->hasVertex(from) || !graph->hasVertex(to))
        {
            cout << "LevelManager error: edge endpoint out of range in " << path << endl;
            delete level;
            return nullptr;
        }
        graph->addEdge(from, to, weight, capacity, directed);
        loadedEdges++;
    }
    if (loadedEdges != eCount)
    {
        cout << "LevelManager error: edge count mismatch in " << path << endl;
        delete level;
        return nullptr;
    }

    // Fill questions
    level->allocateQuestions(qCount);
    pos = qBegin + 1;
    int qIndex = 0;
    while (reader.nextObject(pos, qEnd, objBegin, objEnd))
    {
        string qTypeStr = "";
        string qText = "";
        if (!reader.readString("type", objBegin, objEnd, qTypeStr) ||
            !reader.readString("text", objBegin, objEnd, qText))
        {
            cout << "LevelManager error: malformed question header in " << path << endl;
            delete level;
            return nullptr;
        }

        Question q;
        q.text = qText;

        if (qTypeStr == "degree")
        {
            q.type = Q_DEGREE;
            if (!reader.readInt("vertex", objBegin, objEnd, q.vertexA) ||
                !reader.readInt("expectedNumber", objBegin, objEnd, q.expectedNumber))
            {
                cout << "LevelManager error: malformed degree question in " << path << endl;
                delete level;
                return nullptr;
            }
        }
        else if (qTypeStr == "neighbours")
        {
            q.type = Q_NEIGHBOURS;
            if (!reader.readInt("vertex", objBegin, objEnd, q.vertexA))
            {
                cout << "LevelManager error: missing vertex in neighbours question in " << path << endl;
                delete level;
                return nullptr;
            }
            int setCount = 0;
            int* rawSet = reader.readIntArray("expectedSet", objBegin, objEnd, setCount);
            if (setCount < 0)
            {
                cout << "LevelManager error: malformed expectedSet in " << path << endl;
                delete level;
                return nullptr;
            }
            q.setExpectedSet(rawSet, setCount);
            delete[] rawSet;
            rawSet = nullptr;
        }
        else if (qTypeStr == "matrix")
        {
            q.type = Q_MATRIX;
            if (!reader.readInt("row", objBegin, objEnd, q.row) ||
                !reader.readInt("col", objBegin, objEnd, q.col) ||
                !reader.readInt("expectedNumber", objBegin, objEnd, q.expectedNumber))
            {
                cout << "LevelManager error: malformed matrix question in " << path << endl;
                delete level;
                return nullptr;
            }
        }
        else if (qTypeStr == "choice")
        {
            q.type = Q_CHOICE;
            int optCount = 0;
            string* rawOpts = reader.readStringArray("options", objBegin, objEnd, optCount);
            if (optCount <= 0 || rawOpts == nullptr)
            {
                delete[] rawOpts;
                cout << "LevelManager error: malformed choice options in " << path << endl;
                delete level;
                return nullptr;
            }
            if (!reader.readInt("expectedOption", objBegin, objEnd, q.expectedOption))
            {
                delete[] rawOpts;
                cout << "LevelManager error: missing expectedOption in " << path << endl;
                delete level;
                return nullptr;
            }
            q.setOptions(rawOpts, optCount);
            delete[] rawOpts;
            rawOpts = nullptr;
        }
        else
        {
            cout << "LevelManager error: unknown question type '" << qTypeStr << "' in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setQuestion(qIndex, q);
        qIndex++;
    }

    if (qIndex != qCount)
    {
        cout << "LevelManager error: question count mismatch in " << path << endl;
        delete level;
        return nullptr;
    }

    currentLevel = level;
    return currentLevel;
}
