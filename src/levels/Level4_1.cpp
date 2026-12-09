#include "levels/Level4_1.h"
#include "engine/Validator.h"
using namespace std;

void TopoGame::initializeEmpty()
{
    dataRoundA = nullptr;
    dataRoundB = nullptr;
    graphPtr = nullptr;
    scoreManager = &ownedScore;
    round = 0;
    vertexCount = 0;
    indegree = nullptr;
    placed = nullptr;
    order = nullptr;
    placedCount = 0;
    claimedImpossibleCorrectly = false;
    roundAOrder = nullptr;
    roundAOrderCount = 0;
    roundACompleted = false;
    roundBCompleted = false;
    status = STATUS_PLAYING;
    lastWrongVertex = -1;
    lastMessage = "";
}

void TopoGame::clearArrays()
{
    delete[] indegree;
    indegree = nullptr;

    delete[] placed;
    placed = nullptr;

    delete[] order;
    order = nullptr;

    delete[] roundAOrder;
    roundAOrder = nullptr;

    vertexCount = 0;
    placedCount = 0;
    roundAOrderCount = 0;
}

void TopoGame::copyFrom(const TopoGame& other)
{
    dataRoundA = other.dataRoundA;
    dataRoundB = other.dataRoundB;
    graphPtr = other.graphPtr;
    ownedScore = other.ownedScore;
    scoreManager = (other.scoreManager == &other.ownedScore || other.scoreManager == nullptr)
        ? &ownedScore : other.scoreManager;
    round = other.round;
    vertexCount = other.vertexCount;
    placedCount = other.placedCount;
    claimedImpossibleCorrectly = other.claimedImpossibleCorrectly;
    roundAOrderCount = other.roundAOrderCount;
    roundACompleted = other.roundACompleted;
    roundBCompleted = other.roundBCompleted;
    status = other.status;
    lastWrongVertex = other.lastWrongVertex;
    lastMessage = other.lastMessage;

    if (vertexCount > 0)
    {
        if (other.indegree != nullptr)
        {
            indegree = new int[vertexCount];
            for (int i = 0; i < vertexCount; i++) indegree[i] = other.indegree[i];
        }
        if (other.placed != nullptr)
        {
            placed = new bool[vertexCount];
            for (int i = 0; i < vertexCount; i++) placed[i] = other.placed[i];
        }
        if (other.order != nullptr)
        {
            order = new int[vertexCount];
            for (int i = 0; i < vertexCount; i++) order[i] = other.order[i];
        }
    }
    if (roundAOrderCount > 0 && other.roundAOrder != nullptr)
    {
        roundAOrder = new int[roundAOrderCount];
        for (int i = 0; i < roundAOrderCount; i++) roundAOrder[i] = other.roundAOrder[i];
    }
}

TopoGame::TopoGame()
{
    initializeEmpty();
}

TopoGame::TopoGame(const Graph& g)
{
    initializeEmpty();
    if (scoreManager != nullptr) scoreManager->startAttempt(4);
    beginRound(0, &g);
}

TopoGame::TopoGame(const TopoGame& other)
{
    initializeEmpty();
    copyFrom(other);
}

TopoGame& TopoGame::operator=(const TopoGame& other)
{
    if (this == &other) return *this;
    clearArrays();
    copyFrom(other);
    return *this;
}

TopoGame::~TopoGame()
{
    clearArrays();
}

void TopoGame::beginRound(int newRound, const Graph* g)
{
    delete[] indegree;
    delete[] placed;
    delete[] order;
    indegree = nullptr;
    placed = nullptr;
    order = nullptr;

    round = newRound;
    graphPtr = g;
    placedCount = 0;
    claimedImpossibleCorrectly = false;
    lastWrongVertex = -1;

    if (g == nullptr)
    {
        vertexCount = 0;
        return;
    }

    vertexCount = g->getVertexCount();
    int allocN = (vertexCount > 0) ? vertexCount : 1;
    indegree = new int[allocN];
    placed = new bool[allocN];
    order = new int[allocN];

    for (int i = 0; i < vertexCount; i++)
    {
        indegree[i] = 0;
        placed[i] = false;
        order[i] = -1;
    }
    for (int i = 0; i < g->getEdgeCount(); i++)
    {
        Edge e = g->getEdge(i);
        if (e.to >= 0 && e.to < vertexCount)
        {
            indegree[e.to] = indegree[e.to] + 1;
        }
    }

    lastMessage = (round == 0)
        ? "Round A: Click an available task (indegree = 0) to add it to the heist schedule."
        : "Round B: Schedule tasks with indegree = 0, or press IMPOSSIBLE if a cycle deadlocks the schedule.";
}

void TopoGame::setLevelData(LevelData* newRoundA, LevelData* newRoundB)
{
    dataRoundA = newRoundA;
    dataRoundB = newRoundB;
}

void TopoGame::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = (newScoreManager != nullptr) ? newScoreManager : &ownedScore;
}

void TopoGame::start()
{
    clearArrays();
    roundACompleted = false;
    roundBCompleted = false;
    status = STATUS_PLAYING;

    if (dataRoundA == nullptr || dataRoundA->getGraph() == nullptr)
    {
        graphPtr = nullptr;
        return;
    }
    if (scoreManager != nullptr)
    {
        scoreManager->startAttempt(dataRoundA->getMaxHeat());
    }
    beginRound(0, dataRoundA->getGraph());
}

void TopoGame::recordMistake()
{
    LevelData* curData = getCurrentData();
    int penalty = (curData != nullptr) ? curData->getMistakePenalty() : 1;
    if (scoreManager != nullptr)
    {
        scoreManager->addMistake(penalty);
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
}

void TopoGame::advanceAfterRoundWin()
{
    if (round == 0)
    {
        delete[] roundAOrder;
        roundAOrderCount = placedCount;
        roundAOrder = (roundAOrderCount > 0) ? new int[roundAOrderCount] : nullptr;
        for (int i = 0; i < roundAOrderCount; i++)
        {
            roundAOrder[i] = order[i];
        }
        roundACompleted = true;

        if (dataRoundB != nullptr && dataRoundB->getGraph() != nullptr)
        {
            beginRound(1, dataRoundB->getGraph());
            return;
        }
    }
    else
    {
        roundBCompleted = true;
    }
    status = STATUS_WON;
}

int TopoGame::getIndegree(int v) const { return (v >= 0 && v < vertexCount && indegree != nullptr) ? indegree[v] : 0; }
bool TopoGame::isPlaced(int v) const { return (v >= 0 && v < vertexCount && placed != nullptr) ? placed[v] : false; }
bool TopoGame::isAvailable(int v) const { return v >= 0 && v < vertexCount && placed != nullptr && indegree != nullptr && !placed[v] && indegree[v] == 0; }
int TopoGame::getPlacedCount() const { return placedCount; }
int TopoGame::getPlacedVertex(int p) const { return (p >= 0 && p < placedCount && order != nullptr) ? order[p] : -1; }
int TopoGame::getLastWrongVertex() const { return lastWrongVertex; }

int TopoGame::getRound() const { return round; }
LevelData* TopoGame::getRoundAData() const { return dataRoundA; }
LevelData* TopoGame::getRoundBData() const { return dataRoundB; }
LevelData* TopoGame::getCurrentData() const { return (round == 0) ? dataRoundA : dataRoundB; }
const Graph* TopoGame::getCurrentGraph() const { return graphPtr; }
bool TopoGame::isRoundACompleted() const { return roundACompleted; }
bool TopoGame::isRoundBCompleted() const { return roundBCompleted; }
const int* TopoGame::getRoundAOrder() const { return roundAOrder; }
int TopoGame::getRoundAOrderCount() const { return roundAOrderCount; }

int TopoGame::getStatus() const { return status; }
int TopoGame::getStars() const { return (scoreManager != nullptr) ? scoreManager->calculateStars(status == STATUS_WON) : 0; }
int TopoGame::getHeat() const { return (scoreManager != nullptr) ? scoreManager->getHeat() : 0; }
int TopoGame::getMaxHeat() const { return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 1; }
int TopoGame::getMistakes() const { return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0; }
bool TopoGame::wasHelpUsed() const { return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false; }
string TopoGame::getLastMessage() const { return lastMessage; }
ScoreManager& TopoGame::getScore() { return *scoreManager; }

bool TopoGame::isFinished() const
{
    if (status != STATUS_PLAYING) return true;
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted()) return true;
    if (claimedImpossibleCorrectly) return true;
    return placedCount == vertexCount && vertexCount > 0;
}

bool TopoGame::submitVertex(int v)
{
    if (status != STATUS_PLAYING || graphPtr == nullptr) return false;
    if (!isAvailable(v))
    {
        lastWrongVertex = v;
        recordMistake();
        if (v >= 0 && v < vertexCount)
        {
            if (isPlaced(v))
            {
                lastMessage = "Wrong: " + graphPtr->getVertex(v).label + " is already scheduled.";
            }
            else
            {
                lastMessage = "Wrong: " + graphPtr->getVertex(v).label + " still has " +
                    to_string(getIndegree(v)) + " unfinished prerequisite(s).";
            }
        }
        return false;
    }

    lastWrongVertex = -1;
    placed[v] = true;
    order[placedCount] = v;
    placedCount = placedCount + 1;

    int outCount = graphPtr->getOutCount(v);
    for (int i = 0; i < outCount; i++)
    {
        int edgeIdx = graphPtr->getOutEdgeIndex(v, i);
        Edge e = graphPtr->getEdge(edgeIdx);
        if (e.directed && e.from == v && e.to >= 0 && e.to < vertexCount)
        {
            indegree[e.to] = indegree[e.to] - 1;
        }
    }

    lastMessage = "Placed " + graphPtr->getVertex(v).label + " (" + to_string(placedCount) + "/" + to_string(vertexCount) + ").";
    if (placedCount == vertexCount)
    {
        advanceAfterRoundWin();
    }
    return true;
}

bool TopoGame::claimImpossible()
{
    if (status != STATUS_PLAYING || graphPtr == nullptr) return false;

    Validator validator;
    if (validator.hasDirectedCycleDFS(const_cast<Graph*>(graphPtr)))
    {
        lastWrongVertex = -1;
        claimedImpossibleCorrectly = true;
        lastMessage = "Correct! A directed cycle makes a complete topological order impossible.";
        advanceAfterRoundWin();
        return true;
    }

    recordMistake();
    lastMessage = "Wrong: this graph is a DAG - a valid topological order exists!";
    return false;
}

bool TopoGame::step()
{
    if (status != STATUS_PLAYING || graphPtr == nullptr) return false;
    for (int v = 0; v < vertexCount; v++)
    {
        if (isAvailable(v))
        {
            return submitVertex(v);
        }
    }
    return claimImpossible();
}

void TopoGame::run()
{
    if (status != STATUS_PLAYING) return;
    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }
    while (status == STATUS_PLAYING)
    {
        if (!step()) break;
    }
}

bool TopoGame::finish(string& reason)
{
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted())
    {
        reason = "Heat reached the limit";
        return false;
    }
    if (claimedImpossibleCorrectly)
    {
        reason = "OK: the graph really contains a directed cycle";
        return true;
    }
    if (graphPtr == nullptr)
    {
        reason = "No graph";
        return false;
    }
    Validator validator;
    return validator.validateTopologicalOrder(const_cast<Graph*>(graphPtr), order, placedCount, reason);
}
