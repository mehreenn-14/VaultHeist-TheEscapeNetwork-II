#include "engine/LevelManager.h"
#include "engine/JsonReader.h"
#include <iostream>
using namespace std;

// ===================== Question =====================

void Question::initializeEmpty()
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

void LevelData::initializeEmpty()
{
    id = "";
    title = "";
    objective = "";
    act = 1;
    maxHeat = 3;
    levelKind = LEVEL_QUIZ;
    startVertex = 0;
    showWeights = true;
    g = nullptr;
    questions = nullptr;
    qcount = 0;
    expectedBfsOrder = nullptr;
    expectedBfsOrderCount = 0;
    expectedBfsParent = nullptr;
    expectedBfsParentCount = 0;
    expectedDfsOrder = nullptr;
    expectedDfsOrderCount = 0;
    expectedDfsParent = nullptr;
    expectedDfsParentCount = 0;
    expectedComponentId = nullptr;
    expectedComponentIdCount = 0;
    expectedHasCycle = false;
    expectedCycleEdges = nullptr;
    expectedCycleEdgesCount = 0;
    source = 0;
    target = -1;
    mistakePenalty = 1;
    expectedDist = nullptr;
    expectedDistCount = 0;
    expectedOptimalCost = 0;
    expectedOptimalPath = nullptr;
    expectedOptimalPathCount = 0;
    expectedNegativeCycle = false;
    trapFile = "";
    expectedMstWeight = 0;
    expectedMstEdges = nullptr;
    expectedMstEdgesCount = 0;
    expectedTopoOrder = nullptr;
    expectedTopoOrderCount = 0;
    expectedHasDirectedCycle = false;
    expectedIsBipartite = true;
    expectedBipartiteColors = nullptr;
    expectedBipartiteColorsCount = 0;
    sink = -1;
    expectedBridges = nullptr;
    expectedBridgesCount = 0;
    expectedCutVertices = nullptr;
    expectedCutVerticesCount = 0;
    expectedDisc = nullptr;
    expectedDiscCount = 0;
    expectedLow = nullptr;
    expectedLowCount = 0;
    expectedMaxFlow = 0;
    expectedCutValue = 0;
    expectedCutSet = nullptr;
    expectedCutSetCount = 0;
}

void LevelData::clear()
{
    delete g;
    g = nullptr;

    delete[] questions;
    questions = nullptr;
    qcount = 0;

    delete[] expectedBfsOrder;
    expectedBfsOrder = nullptr;
    expectedBfsOrderCount = 0;

    delete[] expectedBfsParent;
    expectedBfsParent = nullptr;
    expectedBfsParentCount = 0;

    delete[] expectedDfsOrder;
    expectedDfsOrder = nullptr;
    expectedDfsOrderCount = 0;

    delete[] expectedDfsParent;
    expectedDfsParent = nullptr;
    expectedDfsParentCount = 0;

    delete[] expectedComponentId;
    expectedComponentId = nullptr;
    expectedComponentIdCount = 0;

    delete[] expectedCycleEdges;
    expectedCycleEdges = nullptr;
    expectedCycleEdgesCount = 0;

    expectedHasCycle = false;

    delete[] expectedDist;
    expectedDist = nullptr;
    expectedDistCount = 0;

    delete[] expectedOptimalPath;
    expectedOptimalPath = nullptr;
    expectedOptimalPathCount = 0;

    source = 0;
    target = -1;
    mistakePenalty = 1;
    expectedOptimalCost = 0;
    expectedNegativeCycle = false;
    trapFile = "";

    delete[] expectedMstEdges;
    expectedMstEdges = nullptr;
    expectedMstEdgesCount = 0;

    delete[] expectedTopoOrder;
    expectedTopoOrder = nullptr;
    expectedTopoOrderCount = 0;

    delete[] expectedBipartiteColors;
    expectedBipartiteColors = nullptr;
    expectedBipartiteColorsCount = 0;

    expectedMstWeight = 0;
    expectedHasDirectedCycle = false;
    expectedIsBipartite = true;

    delete[] expectedBridges;
    expectedBridges = nullptr;
    expectedBridgesCount = 0;

    delete[] expectedCutVertices;
    expectedCutVertices = nullptr;
    expectedCutVerticesCount = 0;

    delete[] expectedDisc;
    expectedDisc = nullptr;
    expectedDiscCount = 0;

    delete[] expectedLow;
    expectedLow = nullptr;
    expectedLowCount = 0;

    delete[] expectedCutSet;
    expectedCutSet = nullptr;
    expectedCutSetCount = 0;

    sink = -1;
    expectedMaxFlow = 0;
    expectedCutValue = 0;
}

void LevelData::copyIntArray(int*& dest, int& destCount, const int* src, int srcCount)
{
    delete[] dest;
    dest = nullptr;
    destCount = 0;

    if (src != nullptr && srcCount > 0)
    {
        destCount = srcCount;
        dest = new int[destCount];
        for (int i = 0; i < destCount; i++)
        {
            dest[i] = src[i];
        }
    }
}

void LevelData::copyFrom(const LevelData& other)
{
    id = other.id;
    title = other.title;
    objective = other.objective;
    act = other.act;
    maxHeat = other.maxHeat;
    levelKind = other.levelKind;
    startVertex = other.startVertex;
    showWeights = other.showWeights;
    expectedHasCycle = other.expectedHasCycle;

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

    copyIntArray(expectedBfsOrder, expectedBfsOrderCount, other.expectedBfsOrder, other.expectedBfsOrderCount);
    copyIntArray(expectedBfsParent, expectedBfsParentCount, other.expectedBfsParent, other.expectedBfsParentCount);
    copyIntArray(expectedDfsOrder, expectedDfsOrderCount, other.expectedDfsOrder, other.expectedDfsOrderCount);
    copyIntArray(expectedDfsParent, expectedDfsParentCount, other.expectedDfsParent, other.expectedDfsParentCount);
    copyIntArray(expectedComponentId, expectedComponentIdCount, other.expectedComponentId, other.expectedComponentIdCount);
    copyIntArray(expectedCycleEdges, expectedCycleEdgesCount, other.expectedCycleEdges, other.expectedCycleEdgesCount);

    source = other.source;
    target = other.target;
    mistakePenalty = other.mistakePenalty;
    expectedOptimalCost = other.expectedOptimalCost;
    expectedNegativeCycle = other.expectedNegativeCycle;
    trapFile = other.trapFile;
    copyIntArray(expectedDist, expectedDistCount, other.expectedDist, other.expectedDistCount);
    copyIntArray(expectedOptimalPath, expectedOptimalPathCount, other.expectedOptimalPath, other.expectedOptimalPathCount);

    expectedMstWeight = other.expectedMstWeight;
    expectedHasDirectedCycle = other.expectedHasDirectedCycle;
    expectedIsBipartite = other.expectedIsBipartite;
    copyIntArray(expectedMstEdges, expectedMstEdgesCount, other.expectedMstEdges, other.expectedMstEdgesCount);
    copyIntArray(expectedTopoOrder, expectedTopoOrderCount, other.expectedTopoOrder, other.expectedTopoOrderCount);
    copyIntArray(expectedBipartiteColors, expectedBipartiteColorsCount, other.expectedBipartiteColors, other.expectedBipartiteColorsCount);

    sink = other.sink;
    expectedMaxFlow = other.expectedMaxFlow;
    expectedCutValue = other.expectedCutValue;
    copyIntArray(expectedBridges, expectedBridgesCount, other.expectedBridges, other.expectedBridgesCount);
    copyIntArray(expectedCutVertices, expectedCutVerticesCount, other.expectedCutVertices, other.expectedCutVerticesCount);
    copyIntArray(expectedDisc, expectedDiscCount, other.expectedDisc, other.expectedDiscCount);
    copyIntArray(expectedLow, expectedLowCount, other.expectedLow, other.expectedLowCount);
    copyIntArray(expectedCutSet, expectedCutSetCount, other.expectedCutSet, other.expectedCutSetCount);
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

void LevelData::setLevelKind(int newLevelKind)
{
    levelKind = newLevelKind;
}

void LevelData::setStartVertex(int newStartVertex)
{
    startVertex = newStartVertex;
}

void LevelData::setShowWeights(bool newShowWeights)
{
    showWeights = newShowWeights;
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

void LevelData::setExpectedBfs(const int* newOrder, int newOrderCount, const int* newParent, int newParentCount)
{
    copyIntArray(expectedBfsOrder, expectedBfsOrderCount, newOrder, newOrderCount);
    copyIntArray(expectedBfsParent, expectedBfsParentCount, newParent, newParentCount);
}

void LevelData::setExpectedDfs(const int* newOrder, int newOrderCount, const int* newParent, int newParentCount)
{
    copyIntArray(expectedDfsOrder, expectedDfsOrderCount, newOrder, newOrderCount);
    copyIntArray(expectedDfsParent, expectedDfsParentCount, newParent, newParentCount);
}

void LevelData::setExpectedComponentId(const int* newCompId, int newCount)
{
    copyIntArray(expectedComponentId, expectedComponentIdCount, newCompId, newCount);
}

void LevelData::setExpectedCycle(bool newHasCycle, const int* newCycleEdges, int newCycleEdgeCount)
{
    expectedHasCycle = newHasCycle;
    copyIntArray(expectedCycleEdges, expectedCycleEdgesCount, newCycleEdges, newCycleEdgeCount);
}

void LevelData::setSource(int newSource)
{
    source = newSource;
}

void LevelData::setTarget(int newTarget)
{
    target = newTarget;
}

void LevelData::setMistakePenalty(int newPenalty)
{
    mistakePenalty = newPenalty;
}

void LevelData::setExpectedDist(const int* newDist, int newCount)
{
    copyIntArray(expectedDist, expectedDistCount, newDist, newCount);
}

void LevelData::setExpectedOptimalCost(int newCost)
{
    expectedOptimalCost = newCost;
}

void LevelData::setExpectedOptimalPath(const int* newPath, int newCount)
{
    copyIntArray(expectedOptimalPath, expectedOptimalPathCount, newPath, newCount);
}

void LevelData::setExpectedNegativeCycle(bool newFlag)
{
    expectedNegativeCycle = newFlag;
}

void LevelData::setTrapFile(string newTrapFile)
{
    trapFile = newTrapFile;
}

void LevelData::setStart(int newStart)
{
    startVertex = newStart;
}

void LevelData::setSink(int newSink)
{
    sink = newSink;
}

void LevelData::setExpectedBridges(const int* newBridges, int newCount)
{
    copyIntArray(expectedBridges, expectedBridgesCount, newBridges, newCount);
}

void LevelData::setExpectedCutVertices(const int* newCuts, int newCount)
{
    copyIntArray(expectedCutVertices, expectedCutVerticesCount, newCuts, newCount);
}

void LevelData::setExpectedDisc(const int* newDisc, int newCount)
{
    copyIntArray(expectedDisc, expectedDiscCount, newDisc, newCount);
}

void LevelData::setExpectedLow(const int* newLow, int newCount)
{
    copyIntArray(expectedLow, expectedLowCount, newLow, newCount);
}

void LevelData::setExpectedMaxFlow(int newMaxFlow)
{
    expectedMaxFlow = newMaxFlow;
}

void LevelData::setExpectedCutValue(int newCutValue)
{
    expectedCutValue = newCutValue;
}

void LevelData::setExpectedCutSet(const int* newCutSet, int newCount)
{
    copyIntArray(expectedCutSet, expectedCutSetCount, newCutSet, newCount);
}

void LevelData::setExpectedMst(int newWeight, const int* newEdges, int newCount)
{
    expectedMstWeight = newWeight;
    copyIntArray(expectedMstEdges, expectedMstEdgesCount, newEdges, newCount);
}

void LevelData::setExpectedTopo(bool newHasCycle, const int* newOrder, int newCount)
{
    expectedHasDirectedCycle = newHasCycle;
    copyIntArray(expectedTopoOrder, expectedTopoOrderCount, newOrder, newCount);
}

void LevelData::setExpectedBipartite(bool newIsBipartite, const int* newColors, int newCount)
{
    expectedIsBipartite = newIsBipartite;
    copyIntArray(expectedBipartiteColors, expectedBipartiteColorsCount, newColors, newCount);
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

int LevelData::getLevelKind() const
{
    return levelKind;
}

int LevelData::getStartVertex() const
{
    return startVertex;
}

bool LevelData::getShowWeights() const
{
    return showWeights;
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

const int* LevelData::getExpectedBfsOrder() const
{
    return expectedBfsOrder;
}

int LevelData::getExpectedBfsOrderCount() const
{
    return expectedBfsOrderCount;
}

const int* LevelData::getExpectedBfsParent() const
{
    return expectedBfsParent;
}

int LevelData::getExpectedBfsParentCount() const
{
    return expectedBfsParentCount;
}

const int* LevelData::getExpectedDfsOrder() const
{
    return expectedDfsOrder;
}

int LevelData::getExpectedDfsOrderCount() const
{
    return expectedDfsOrderCount;
}

const int* LevelData::getExpectedDfsParent() const
{
    return expectedDfsParent;
}

int LevelData::getExpectedDfsParentCount() const
{
    return expectedDfsParentCount;
}

const int* LevelData::getExpectedComponentId() const
{
    return expectedComponentId;
}

int LevelData::getExpectedComponentIdCount() const
{
    return expectedComponentIdCount;
}

bool LevelData::getExpectedHasCycle() const
{
    return expectedHasCycle;
}

const int* LevelData::getExpectedCycleEdges() const
{
    return expectedCycleEdges;
}

int LevelData::getExpectedCycleEdgesCount() const
{
    return expectedCycleEdgesCount;
}

int LevelData::getSource() const
{
    return source;
}

int LevelData::getTarget() const
{
    return target;
}

int LevelData::getMistakePenalty() const
{
    return mistakePenalty;
}

const int* LevelData::getExpectedDist() const
{
    return expectedDist;
}

int LevelData::getExpectedDistCount() const
{
    return expectedDistCount;
}

int LevelData::getExpectedOptimalCost() const
{
    return expectedOptimalCost;
}

const int* LevelData::getExpectedOptimalPath() const
{
    return expectedOptimalPath;
}

int LevelData::getExpectedOptimalPathCount() const
{
    return expectedOptimalPathCount;
}

bool LevelData::getExpectedNegativeCycle() const
{
    return expectedNegativeCycle;
}

string LevelData::getTrapFile() const
{
    return trapFile;
}

int LevelData::getStart() const
{
    return startVertex;
}

int LevelData::getSink() const
{
    return sink;
}

const int* LevelData::getExpectedBridges() const
{
    return expectedBridges;
}

int LevelData::getExpectedBridgesCount() const
{
    return expectedBridgesCount;
}

const int* LevelData::getExpectedCutVertices() const
{
    return expectedCutVertices;
}

int LevelData::getExpectedCutVerticesCount() const
{
    return expectedCutVerticesCount;
}

const int* LevelData::getExpectedDisc() const
{
    return expectedDisc;
}

int LevelData::getExpectedDiscCount() const
{
    return expectedDiscCount;
}

const int* LevelData::getExpectedLow() const
{
    return expectedLow;
}

int LevelData::getExpectedLowCount() const
{
    return expectedLowCount;
}

int LevelData::getExpectedMaxFlow() const
{
    return expectedMaxFlow;
}

int LevelData::getExpectedCutValue() const
{
    return expectedCutValue;
}

const int* LevelData::getExpectedCutSet() const
{
    return expectedCutSet;
}

int LevelData::getExpectedCutSetCount() const
{
    return expectedCutSetCount;
}

int LevelData::getExpectedMstWeight() const
{
    return expectedMstWeight;
}

const int* LevelData::getExpectedMstEdges() const
{
    return expectedMstEdges;
}

int LevelData::getExpectedMstEdgesCount() const
{
    return expectedMstEdgesCount;
}

const int* LevelData::getExpectedTopoOrder() const
{
    return expectedTopoOrder;
}

int LevelData::getExpectedTopoOrderCount() const
{
    return expectedTopoOrderCount;
}

bool LevelData::getExpectedHasDirectedCycle() const
{
    return expectedHasDirectedCycle;
}

bool LevelData::getExpectedIsBipartite() const
{
    return expectedIsBipartite;
}

const int* LevelData::getExpectedBipartiteColors() const
{
    return expectedBipartiteColors;
}

int LevelData::getExpectedBipartiteColorsCount() const
{
    return expectedBipartiteColorsCount;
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

// read json metadata, build graph, and load level answers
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
        !reader.readString("objective", 0, fullEnd, levelObj))
    {
        cout << "LevelManager error: missing top-level metadata in " << path << endl;
        return nullptr;
    }
    reader.readInt("act", 0, fullEnd, levelAct);

    bool levelShowWeights = true;
    reader.readBool("showWeights", 0, fullEnd, levelShowWeights);

    // Locate vertices and edges arrays
    int vBegin = 0, vEnd = 0;
    int eBegin = 0, eEnd = 0;
    if (!reader.getArrayRange("vertices", 0, fullEnd, vBegin, vEnd) ||
        !reader.getArrayRange("edges", 0, fullEnd, eBegin, eEnd))
    {
        cout << "LevelManager error: missing vertices or edges array in " << path << endl;
        return nullptr;
    }

    int qBegin = 0, qEnd = 0;
    bool hasQuestions = reader.getArrayRange("questions", 0, fullEnd, qBegin, qEnd);

    int levelKind = hasQuestions ? LEVEL_QUIZ : LEVEL_TRAVERSAL;
    reader.readInt("kind", 0, fullEnd, levelKind);

    bool hasMaxHeat = reader.readInt("maxHeat", 0, fullEnd, levelMaxHeat);
    if (!hasMaxHeat && levelKind != LEVEL_DIJKSTRA)
    {
        cout << "LevelManager error: missing maxHeat in " << path << endl;
        return nullptr;
    }

    int vCount = reader.countObjects(vBegin, vEnd);
    int eCount = reader.countObjects(eBegin, eEnd);
    if (vCount <= 0 || eCount < 0)
    {
        cout << "LevelManager error: invalid vertex or edge counts in " << path << endl;
        return nullptr;
    }

    int qCount = 0;
    if (levelKind == LEVEL_QUIZ)
    {
        if (!hasQuestions)
        {
            cout << "LevelManager error: missing questions array in " << path << endl;
            return nullptr;
        }
        qCount = reader.countObjects(qBegin, qEnd);
        if (qCount <= 0)
        {
            cout << "LevelManager error: invalid question count in " << path << endl;
            return nullptr;
        }
    }

    LevelData* level = new LevelData();
    level->setMeta(levelId, levelTitle, levelObj, levelAct, levelMaxHeat);
    level->setLevelKind(levelKind);
    level->setShowWeights(levelShowWeights);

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

    // Fill edges (negative street costs are allowed only for Bellman-Ford levels)
    pos = eBegin + 1;
    int loadedEdges = 0;
    while (reader.nextObject(pos, eEnd, objBegin, objEnd))
    {
        int from = -1;
        int to = -1;
        int weight = 1;
        int capacity = 0;
        bool directed = false;
        bool hasWeight = reader.readInt("weight", objBegin, objEnd, weight);
        bool hasCapacity = reader.readInt("capacity", objBegin, objEnd, capacity);
        if (!reader.readInt("from", objBegin, objEnd, from) ||
            !reader.readInt("to", objBegin, objEnd, to) ||
            !reader.readBool("directed", objBegin, objEnd, directed) ||
            (levelKind != LEVEL_MAXFLOW && !hasWeight) ||
            (levelKind == LEVEL_MAXFLOW && !hasCapacity))
        {
            cout << "LevelManager error: malformed edge entry in " << path << endl;
            delete level;
            return nullptr;
        }
        if (weight < 0 && levelKind != LEVEL_BELLMAN)
        {
            cout << "LevelManager error: negative street cost only allowed in Bellman-Ford levels in " << path << endl;
            delete level;
            return nullptr;
        }
        if (levelKind == LEVEL_MAXFLOW && capacity < 0)
        {
            cout << "LevelManager error: negative street capacity is not allowed in " << path << endl;
            delete level;
            return nullptr;
        }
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

    if (levelKind == LEVEL_QUIZ)
    {
        level->setLevelKind(LEVEL_QUIZ);

        // Fill questions (Level 1.1 quiz format)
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
    }
    else if (levelKind == LEVEL_TRAVERSAL)
    {
        level->setLevelKind(LEVEL_TRAVERSAL);

        int startV = 0;
        bool hasCyc = false;
        if (!reader.readInt("startVertex", 0, fullEnd, startV) ||
            !reader.readBool("expectedHasCycle", 0, fullEnd, hasCyc))
        {
            cout << "LevelManager error: missing traversal metadata in " << path << endl;
            delete level;
            return nullptr;
        }
        if (!graph->hasVertex(startV))
        {
            cout << "LevelManager error: startVertex out of range in " << path << endl;
            delete level;
            return nullptr;
        }
        level->setStartVertex(startV);

        int bfsOrderCount = -1;
        int* bfsOrder = reader.readIntArray("expectedBfsOrder", 0, fullEnd, bfsOrderCount);
        int bfsParentCount = -1;
        int* bfsParent = reader.readIntArray("expectedBfsParent", 0, fullEnd, bfsParentCount);
        int dfsOrderCount = -1;
        int* dfsOrder = reader.readIntArray("expectedDfsOrder", 0, fullEnd, dfsOrderCount);
        int dfsParentCount = -1;
        int* dfsParent = reader.readIntArray("expectedDfsParent", 0, fullEnd, dfsParentCount);
        int compIdCount = -1;
        int* compId = reader.readIntArray("expectedComponentId", 0, fullEnd, compIdCount);
        int cycEdgesCount = -1;
        int* cycEdges = reader.readIntArray("expectedCycleEdges", 0, fullEnd, cycEdgesCount);

        if (bfsOrderCount < 0 || bfsParentCount < 0 ||
            dfsOrderCount < 0 || dfsParentCount < 0 ||
            compIdCount < 0 || cycEdgesCount < 0)
        {
            delete[] bfsOrder;
            delete[] bfsParent;
            delete[] dfsOrder;
            delete[] dfsParent;
            delete[] compId;
            delete[] cycEdges;
            cout << "LevelManager error: missing or malformed traversal expected arrays in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setExpectedBfs(bfsOrder, bfsOrderCount, bfsParent, bfsParentCount);
        level->setExpectedDfs(dfsOrder, dfsOrderCount, dfsParent, dfsParentCount);
        level->setExpectedComponentId(compId, compIdCount);
        level->setExpectedCycle(hasCyc, cycEdges, cycEdgesCount);

        delete[] bfsOrder;
        delete[] bfsParent;
        delete[] dfsOrder;
        delete[] dfsParent;
        delete[] compId;
        delete[] cycEdges;
    }
    else if (levelKind == LEVEL_DIJKSTRA)
    {
        level->setLevelKind(LEVEL_DIJKSTRA);

        int src = 0;
        int tgt = -1;
        int penalty = 2;
        int optCost = 0;
        if (!reader.readInt("source", 0, fullEnd, src) ||
            !reader.readInt("target", 0, fullEnd, tgt) ||
            !reader.readInt("expectedOptimalCost", 0, fullEnd, optCost))
        {
            cout << "LevelManager error: missing Dijkstra metadata in " << path << endl;
            delete level;
            return nullptr;
        }
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);

        if (!graph->hasVertex(src) || !graph->hasVertex(tgt))
        {
            cout << "LevelManager error: source or target out of range in " << path << endl;
            delete level;
            return nullptr;
        }

        int expDistCount = -1;
        int* expDist = reader.readIntArray("expectedDist", 0, fullEnd, expDistCount);
        int expPathCount = -1;
        int* expPath = reader.readIntArray("expectedOptimalPath", 0, fullEnd, expPathCount);

        if (expDistCount != vCount || expPathCount <= 0)
        {
            delete[] expDist;
            delete[] expPath;
            cout << "LevelManager error: missing or malformed Dijkstra expected arrays in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setSource(src);
        level->setTarget(tgt);
        level->setMistakePenalty(penalty);
        level->setExpectedDist(expDist, expDistCount);
        level->setExpectedOptimalCost(optCost);
        level->setExpectedOptimalPath(expPath, expPathCount);
        if (!hasMaxHeat)
        {
            int computedHeat = ((3 * optCost + 1) / 2) + 2;
            level->setMeta(levelId, levelTitle, levelObj, levelAct, computedHeat);
        }

        delete[] expDist;
        delete[] expPath;
    }
    else if (levelKind == LEVEL_BELLMAN)
    {
        level->setLevelKind(LEVEL_BELLMAN);

        int src = 0;
        int penalty = 1;
        bool expNegCyc = false;
        if (!reader.readInt("source", 0, fullEnd, src) ||
            !reader.readBool("expectedNegativeCycle", 0, fullEnd, expNegCyc))
        {
            cout << "LevelManager error: missing Bellman-Ford metadata in " << path << endl;
            delete level;
            return nullptr;
        }
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);

        if (!graph->hasVertex(src))
        {
            cout << "LevelManager error: source out of range in " << path << endl;
            delete level;
            return nullptr;
        }

        string trapPath = "";
        reader.readString("trapFile", 0, fullEnd, trapPath);

        int expDistCount = -1;
        int* expDist = reader.readIntArray("expectedDist", 0, fullEnd, expDistCount);
        if (!expNegCyc && expDistCount != vCount)
        {
            delete[] expDist;
            cout << "LevelManager error: missing or malformed expectedDist for Bellman-Ford round in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setSource(src);
        level->setMistakePenalty(penalty);
        level->setExpectedNegativeCycle(expNegCyc);
        level->setTrapFile(trapPath);
        if (expDist != nullptr && expDistCount > 0)
        {
            level->setExpectedDist(expDist, expDistCount);
        }
        delete[] expDist;
    }
    else if (levelKind == LEVEL_CUTPOINTS)
    {
        level->setLevelKind(LEVEL_CUTPOINTS);

        int startV = 0;
        int penalty = 1;
        if (!reader.readInt("start", 0, fullEnd, startV))
        {
            if (!reader.readInt("startVertex", 0, fullEnd, startV))
            {
                cout << "LevelManager error: missing start vertex in " << path << endl;
                delete level;
                return nullptr;
            }
        }
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);

        if (!graph->hasVertex(startV))
        {
            cout << "LevelManager error: start vertex out of range in " << path << endl;
            delete level;
            return nullptr;
        }

        int bridgesCount = -1;
        int* bridges = reader.readIntArray("expectedBridges", 0, fullEnd, bridgesCount);
        int cutsCount = -1;
        int* cuts = reader.readIntArray("expectedCutVertices", 0, fullEnd, cutsCount);
        int discCount = -1;
        int* discArr = reader.readIntArray("expectedDisc", 0, fullEnd, discCount);
        int lowCount = -1;
        int* lowArr = reader.readIntArray("expectedLow", 0, fullEnd, lowCount);

        if (bridgesCount < 0 || cutsCount < 0 || discCount != vCount || lowCount != vCount)
        {
            delete[] bridges;
            delete[] cuts;
            delete[] discArr;
            delete[] lowArr;
            cout << "LevelManager error: missing or malformed cut-point expected arrays in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setStart(startV);
        level->setMistakePenalty(penalty);
        level->setExpectedBridges(bridges, bridgesCount);
        level->setExpectedCutVertices(cuts, cutsCount);
        level->setExpectedDisc(discArr, discCount);
        level->setExpectedLow(lowArr, lowCount);

        delete[] bridges;
        delete[] cuts;
        delete[] discArr;
        delete[] lowArr;
    }
    else if (levelKind == LEVEL_MAXFLOW)
    {
        level->setLevelKind(LEVEL_MAXFLOW);

        int src = 0;
        int snk = -1;
        int penalty = 1;
        int expFlow = 0;
        int expCut = 0;
        if (!reader.readInt("source", 0, fullEnd, src) ||
            !reader.readInt("sink", 0, fullEnd, snk) ||
            !reader.readInt("expectedMaxFlow", 0, fullEnd, expFlow) ||
            !reader.readInt("expectedCutValue", 0, fullEnd, expCut))
        {
            cout << "LevelManager error: missing max-flow metadata in " << path << endl;
            delete level;
            return nullptr;
        }
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);

        if (!graph->hasVertex(src) || !graph->hasVertex(snk) || src == snk)
        {
            cout << "LevelManager error: source or sink out of range in " << path << endl;
            delete level;
            return nullptr;
        }

        int cutSetCount = -1;
        int* cutSet = reader.readIntArray("expectedCutSet", 0, fullEnd, cutSetCount);
        if (cutSetCount <= 0 || cutSet == nullptr)
        {
            delete[] cutSet;
            cout << "LevelManager error: missing or malformed expectedCutSet in " << path << endl;
            delete level;
            return nullptr;
        }

        level->setSource(src);
        level->setSink(snk);
        level->setMistakePenalty(penalty);
        level->setExpectedMaxFlow(expFlow);
        level->setExpectedCutValue(expCut);
        level->setExpectedCutSet(cutSet, cutSetCount);

        delete[] cutSet;
    }
    else if (levelKind == LEVEL_KRUSKAL || levelKind == LEVEL_PRIM)
    {
        level->setLevelKind(levelKind);

        int penalty = 1;
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);
        level->setMistakePenalty(penalty);

        int startV = 0;
        if (levelKind == LEVEL_PRIM)
        {
            reader.readInt("startVertex", 0, fullEnd, startV);
            if (!graph->hasVertex(startV))
            {
                cout << "LevelManager error: startVertex out of range in " << path << endl;
                delete level;
                return nullptr;
            }
        }
        level->setStartVertex(startV);

        int expWeight = 0;
        if (!reader.readInt("expectedMstWeight", 0, fullEnd, expWeight))
        {
            cout << "LevelManager error: missing expectedMstWeight in " << path << endl;
            delete level;
            return nullptr;
        }
        int expEdgesCount = -1;
        int* expEdges = reader.readIntArray("expectedMstEdges", 0, fullEnd, expEdgesCount);
        if (expEdgesCount < 0)
        {
            delete[] expEdges;
            cout << "LevelManager error: missing or malformed expectedMstEdges in " << path << endl;
            delete level;
            return nullptr;
        }
        level->setExpectedMst(expWeight, expEdges, expEdgesCount);
        delete[] expEdges;
    }
    else if (levelKind == LEVEL_KAHN)
    {
        level->setLevelKind(LEVEL_KAHN);

        int penalty = 1;
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);
        level->setMistakePenalty(penalty);

        bool expCycle = false;
        if (!reader.readBool("expectedHasDirectedCycle", 0, fullEnd, expCycle))
        {
            cout << "LevelManager error: missing expectedHasDirectedCycle in " << path << endl;
            delete level;
            return nullptr;
        }
        string trapPath = "";
        reader.readString("trapFile", 0, fullEnd, trapPath);
        level->setTrapFile(trapPath);

        int expOrdCount = -1;
        int* expOrd = reader.readIntArray("expectedTopoOrder", 0, fullEnd, expOrdCount);
        if (!expCycle && expOrdCount != vCount)
        {
            delete[] expOrd;
            cout << "LevelManager error: missing or malformed expectedTopoOrder in " << path << endl;
            delete level;
            return nullptr;
        }
        level->setExpectedTopo(expCycle, expOrd, (expOrdCount > 0) ? expOrdCount : 0);
        delete[] expOrd;
    }
    else if (levelKind == LEVEL_BIPARTITE)
    {
        level->setLevelKind(LEVEL_BIPARTITE);

        int penalty = 1;
        reader.readInt("mistakePenalty", 0, fullEnd, penalty);
        level->setMistakePenalty(penalty);

        bool expBip = true;
        if (!reader.readBool("expectedIsBipartite", 0, fullEnd, expBip))
        {
            cout << "LevelManager error: missing expectedIsBipartite in " << path << endl;
            delete level;
            return nullptr;
        }
        string trapPath = "";
        reader.readString("trapFile", 0, fullEnd, trapPath);
        level->setTrapFile(trapPath);

        int expColCount = -1;
        int* expCol = reader.readIntArray("expectedBipartiteColors", 0, fullEnd, expColCount);
        if (expBip && expColCount != vCount)
        {
            delete[] expCol;
            cout << "LevelManager error: missing or malformed expectedBipartiteColors in " << path << endl;
            delete level;
            return nullptr;
        }
        level->setExpectedBipartite(expBip, expCol, (expColCount > 0) ? expColCount : 0);
        delete[] expCol;
    }
    else
    {
        cout << "LevelManager error: unknown level kind in " << path << endl;
        delete level;
        return nullptr;
    }

    currentLevel = level;
    return currentLevel;
}
