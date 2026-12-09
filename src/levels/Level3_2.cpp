#include "levels/Level3_2.h"
#include "engine/Validator.h"
#include "core/MinHeap.h"
using namespace std;

void PrimGame::initializeEmpty()
{
    data = nullptr;
    graphPtr = nullptr;
    scoreManager = &ownedScore;
    startVertex = 0;
    inTree = nullptr;
    vertexCount = 0;
    chosen = nullptr;
    chosenCount = 0;
    edgeTotal = 0;
    totalWeight = 0;
    treeSize = 0;
    status = STATUS_PLAYING;
    lastWrongEdge = -1;
    lastMessage = "";
}

void PrimGame::clearArrays()
{
    delete[] inTree;
    inTree = nullptr;

    delete[] chosen;
    chosen = nullptr;

    vertexCount = 0;
    chosenCount = 0;
    edgeTotal = 0;
}

void PrimGame::copyFrom(const PrimGame& other)
{
    data = other.data;
    graphPtr = other.graphPtr;
    ownedScore = other.ownedScore;
    scoreManager = (other.scoreManager == &other.ownedScore || other.scoreManager == nullptr)
        ? &ownedScore : other.scoreManager;
    startVertex = other.startVertex;
    vertexCount = other.vertexCount;
    chosenCount = other.chosenCount;
    edgeTotal = other.edgeTotal;
    totalWeight = other.totalWeight;
    treeSize = other.treeSize;
    status = other.status;
    lastWrongEdge = other.lastWrongEdge;
    lastMessage = other.lastMessage;

    if (vertexCount > 0 && other.inTree != nullptr)
    {
        inTree = new bool[vertexCount];
        for (int i = 0; i < vertexCount; i++) inTree[i] = other.inTree[i];
    }
    if (edgeTotal > 0 && other.chosen != nullptr)
    {
        chosen = new int[edgeTotal];
        for (int i = 0; i < chosenCount; i++) chosen[i] = other.chosen[i];
    }
}

PrimGame::PrimGame()
{
    initializeEmpty();
}

PrimGame::PrimGame(const Graph& g, int startV)
{
    initializeEmpty();
    initFromGraph(&g, startV, 3, 1);
}

PrimGame::PrimGame(const PrimGame& other)
{
    initializeEmpty();
    copyFrom(other);
}

PrimGame& PrimGame::operator=(const PrimGame& other)
{
    if (this == &other) return *this;
    clearArrays();
    copyFrom(other);
    return *this;
}

PrimGame::~PrimGame()
{
    clearArrays();
}

void PrimGame::initFromGraph(const Graph* g, int startV, int maxHeat, int penalty)
{
    clearArrays();
    graphPtr = g;
    startVertex = startV;
    chosenCount = 0;
    totalWeight = 0;
    treeSize = 0;
    status = STATUS_PLAYING;
    lastWrongEdge = -1;
    lastMessage = "";

    if (scoreManager != nullptr)
    {
        scoreManager->startAttempt(maxHeat);
    }

    if (g == nullptr)
    {
        return;
    }

    vertexCount = g->getVertexCount();
    edgeTotal = g->getEdgeCount();
    inTree = new bool[vertexCount > 0 ? vertexCount : 1];
    for (int i = 0; i < vertexCount; i++) inTree[i] = false;
    chosen = new int[edgeTotal > 0 ? edgeTotal : 1];

    if (startVertex >= 0 && startVertex < vertexCount)
    {
        inTree[startVertex] = true;
        treeSize = 1;
        lastMessage = "Tree starts at " + g->getVertex(startVertex).label +
            ". Click the cheapest crossing edge on the map.";
    }
    if (vertexCount <= 1)
    {
        status = STATUS_WON;
    }
    (void)penalty;
}

void PrimGame::setLevelData(LevelData* newData)
{
    data = newData;
}

void PrimGame::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = (newScoreManager != nullptr) ? newScoreManager : &ownedScore;
}

void PrimGame::start()
{
    if (data == nullptr || data->getGraph() == nullptr)
    {
        clearArrays();
        graphPtr = nullptr;
        status = STATUS_PLAYING;
        return;
    }
    initFromGraph(data->getGraph(), data->getStartVertex(), data->getMaxHeat(), data->getMistakePenalty());
}

void PrimGame::recordMistake()
{
    int penalty = (data != nullptr) ? data->getMistakePenalty() : 1;
    if (scoreManager != nullptr)
    {
        scoreManager->addMistake(penalty);
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
}

bool PrimGame::isInTree(int v) const
{
    if (v < 0 || v >= vertexCount || inTree == nullptr) return false;
    return inTree[v];
}

bool PrimGame::isCandidate(int edgeId) const
{
    if (graphPtr == nullptr || inTree == nullptr || edgeId < 0 || edgeId >= edgeTotal) return false;
    Edge e = graphPtr->getEdge(edgeId);
    return inTree[e.from] != inTree[e.to];
}

int PrimGame::cheapestCrossingWeight() const
{
    if (graphPtr == nullptr) return -1;
    int best = -1;
    for (int i = 0; i < edgeTotal; i++)
    {
        if (isCandidate(i))
        {
            int w = graphPtr->getEdge(i).weight;
            if (best == -1 || w < best) best = w;
        }
    }
    return best;
}

bool PrimGame::submitEdge(int edgeId)
{
    if (isFinished() || graphPtr == nullptr) return false;

    int minW = cheapestCrossingWeight();
    if (!isCandidate(edgeId) || graphPtr->getEdge(edgeId).weight != minW)
    {
        lastWrongEdge = edgeId;
        recordMistake();
        if (!isCandidate(edgeId))
        {
            lastMessage = "Wrong: that edge does not cross between the tree and an outside vertex.";
        }
        else
        {
            lastMessage = "Wrong: edge weight " + to_string(graphPtr->getEdge(edgeId).weight) +
                " is not the cheapest crossing weight (" + to_string(minW) + ").";
        }
        return false;
    }

    lastWrongEdge = -1;
    Edge e = graphPtr->getEdge(edgeId);
    int newVertex = inTree[e.from] ? e.to : e.from;
    inTree[newVertex] = true;
    treeSize = treeSize + 1;
    chosen[chosenCount] = edgeId;
    chosenCount = chosenCount + 1;
    totalWeight = totalWeight + e.weight;

    if (treeSize == vertexCount)
    {
        status = STATUS_WON;
        lastMessage = "Added " + graphPtr->getVertex(newVertex).label +
            " via weight " + to_string(e.weight) + ". Prim MST complete! Total weight = " + to_string(totalWeight) + ".";
    }
    else if (cheapestCrossingWeight() == -1)
    {
        status = STATUS_LOST;
        lastMessage = "No crossing edge remains - graph is disconnected.";
    }
    else
    {
        lastMessage = "Added " + graphPtr->getVertex(newVertex).label + " (edge weight " +
            to_string(e.weight) + "). Next cheapest crossing weight is " + to_string(cheapestCrossingWeight()) + ".";
    }
    return true;
}

bool PrimGame::step()
{
    if (isFinished() || graphPtr == nullptr || inTree == nullptr) return false;

    MinHeap heap;
    for (int i = 0; i < edgeTotal; i++)
    {
        if (isCandidate(i))
        {
            Edge e = graphPtr->getEdge(i);
            HeapItem it;
            it.weight = e.weight;
            it.edgeId = e.id;
            it.vertex = inTree[e.from] ? e.to : e.from;
            heap.push(it);
        }
    }

    HeapItem best;
    if (!heap.pop(best)) return false;
    return submitEdge(best.edgeId);
}

void PrimGame::run()
{
    if (isFinished()) return;
    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }
    while (!isFinished())
    {
        if (!step()) break;
    }
}

LevelData* PrimGame::getData() const { return data; }
const Graph* PrimGame::getGraph() const { return graphPtr; }
int PrimGame::getStartVertex() const { return startVertex; }
int PrimGame::getTreeSize() const { return treeSize; }
int PrimGame::getAcceptedCount() const { return chosenCount; }
int PrimGame::getChosenEdge(int index) const { return (index >= 0 && index < chosenCount && chosen != nullptr) ? chosen[index] : -1; }
bool PrimGame::isEdgeChosen(int edgeId) const
{
    if (chosen == nullptr) return false;
    for (int i = 0; i < chosenCount; i++)
    {
        if (chosen[i] == edgeId) return true;
    }
    return false;
}
int PrimGame::getTotalWeight() const { return totalWeight; }
int PrimGame::getCheapestWeight() const { return cheapestCrossingWeight(); }
int PrimGame::getLastWrongEdge() const { return lastWrongEdge; }
int PrimGame::getStatus() const { return status; }
int PrimGame::getStars() const { return (scoreManager != nullptr) ? scoreManager->calculateStars(status == STATUS_WON) : 0; }
int PrimGame::getHeat() const { return (scoreManager != nullptr) ? scoreManager->getHeat() : 0; }
int PrimGame::getMaxHeat() const { return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 1; }
int PrimGame::getMistakes() const { return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0; }
bool PrimGame::wasHelpUsed() const { return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false; }
string PrimGame::getLastMessage() const { return lastMessage; }
ScoreManager& PrimGame::getScore() { return *scoreManager; }

bool PrimGame::isFinished() const
{
    if (status != STATUS_PLAYING) return true;
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted()) return true;
    if (treeSize == vertexCount && vertexCount > 0) return true;
    return cheapestCrossingWeight() == -1;
}

bool PrimGame::finish(int referenceWeight, string& reason)
{
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted())
    {
        reason = "Heat reached the limit";
        return false;
    }
    if (graphPtr == nullptr)
    {
        reason = "No graph";
        return false;
    }
    Validator validator;
    bool ok = validator.validateSpanningTree(const_cast<Graph*>(graphPtr), chosen, chosenCount, totalWeight, reason);
    if (ok && totalWeight != referenceWeight)
    {
        reason = "valid tree but weight " + to_string(totalWeight) + " is not the reference " + to_string(referenceWeight);
        ok = false;
    }
    return ok;
}
