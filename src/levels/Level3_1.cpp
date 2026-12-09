#include "levels/Level3_1.h"
#include "engine/Validator.h"
using namespace std;

void KruskalGame::initializeEmpty()
{
    data = nullptr;
    graphPtr = nullptr;
    scoreManager = &ownedScore;
    sorted = nullptr;
    edgeDecision = nullptr;
    accepted = nullptr;
    edgeTotal = 0;
    position = 0;
    acceptedCount = 0;
    totalWeight = 0;
    status = STATUS_PLAYING;
    lastWrongEdge = -1;
    lastMessage = "";
    uf = nullptr;
}

void KruskalGame::clearArrays()
{
    delete[] sorted;
    sorted = nullptr;

    delete[] edgeDecision;
    edgeDecision = nullptr;

    delete[] accepted;
    accepted = nullptr;

    delete uf;
    uf = nullptr;

    edgeTotal = 0;
}

void KruskalGame::copyFrom(const KruskalGame& other)
{
    data = other.data;
    graphPtr = other.graphPtr;
    ownedScore = other.ownedScore;
    scoreManager = (other.scoreManager == &other.ownedScore || other.scoreManager == nullptr)
        ? &ownedScore : other.scoreManager;
    edgeTotal = other.edgeTotal;
    position = other.position;
    acceptedCount = other.acceptedCount;
    totalWeight = other.totalWeight;
    status = other.status;
    lastWrongEdge = other.lastWrongEdge;
    lastMessage = other.lastMessage;

    if (edgeTotal > 0)
    {
        sorted = new Edge[edgeTotal];
        edgeDecision = new int[edgeTotal];
        accepted = new bool[edgeTotal];
        for (int i = 0; i < edgeTotal; i++)
        {
            sorted[i] = other.sorted[i];
            edgeDecision[i] = other.edgeDecision[i];
            accepted[i] = other.accepted[i];
        }
    }

    if (graphPtr != nullptr)
    {
        int n = graphPtr->getVertexCount();
        uf = new UnionFind(n);
        for (int i = 0; i < edgeTotal; i++)
        {
            if (accepted != nullptr && accepted[i])
            {
                Edge e = graphPtr->getEdge(i);
                uf->unionSets(e.from, e.to);
            }
        }
    }
}

KruskalGame::KruskalGame()
{
    initializeEmpty();
}

KruskalGame::KruskalGame(const Graph& g)
{
    initializeEmpty();
    initFromGraph(&g, 3, 1);
}

KruskalGame::KruskalGame(const KruskalGame& other)
{
    initializeEmpty();
    copyFrom(other);
}

KruskalGame& KruskalGame::operator=(const KruskalGame& other)
{
    if (this == &other) return *this;
    clearArrays();
    copyFrom(other);
    return *this;
}

KruskalGame::~KruskalGame()
{
    clearArrays();
}

void KruskalGame::initFromGraph(const Graph* g, int maxHeat, int penalty)
{
    clearArrays();
    graphPtr = g;
    position = 0;
    acceptedCount = 0;
    totalWeight = 0;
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

    int n = g->getVertexCount();
    edgeTotal = g->getEdgeCount();
    int allocEdges = (edgeTotal > 0) ? edgeTotal : 1;
    sorted = new Edge[allocEdges];
    edgeDecision = new int[allocEdges];
    accepted = new bool[allocEdges];

    for (int i = 0; i < edgeTotal; i++)
    {
        sorted[i] = g->getEdge(i);
        edgeDecision[i] = DEC_PENDING;
        accepted[i] = false;
    }

    mergeSortEdges(sorted, edgeTotal);
    uf = new UnionFind(n);

    if (n <= 1 || edgeTotal == 0)
    {
        if (n <= 1) status = STATUS_WON;
        lastMessage = "All vertices are already connected.";
    }
    else
    {
        Edge firstE = sorted[0];
        lastMessage = "Evaluate cheapest pending edge " + g->getVertex(firstE.from).label + " - " +
            g->getVertex(firstE.to).label + " (weight " + to_string(firstE.weight) + ").";
    }
    (void)penalty;
}

void KruskalGame::setLevelData(LevelData* newData)
{
    data = newData;
}

void KruskalGame::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = (newScoreManager != nullptr) ? newScoreManager : &ownedScore;
}

void KruskalGame::start()
{
    if (data == nullptr || data->getGraph() == nullptr)
    {
        clearArrays();
        graphPtr = nullptr;
        status = STATUS_PLAYING;
        return;
    }
    initFromGraph(data->getGraph(), data->getMaxHeat(), data->getMistakePenalty());
}

void KruskalGame::recordMistake()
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

bool KruskalGame::submitDecision(bool accept)
{
    if (isFinished() || graphPtr == nullptr || uf == nullptr || position >= edgeTotal)
    {
        return false;
    }

    Edge e = sorted[position];
    bool shouldAccept = (uf->find(e.from) != uf->find(e.to));

    if (accept != shouldAccept)
    {
        lastWrongEdge = e.id;
        recordMistake();
        if (shouldAccept)
        {
            lastMessage = "Wrong: " + graphPtr->getVertex(e.from).label + " and " +
                graphPtr->getVertex(e.to).label + " are in different components - this edge should be ACCEPTED.";
        }
        else
        {
            lastMessage = "Wrong: " + graphPtr->getVertex(e.from).label + " and " +
                graphPtr->getVertex(e.to).label + " already share root " + to_string(uf->find(e.from)) +
                " - accepting would create a cycle!";
        }
        return false;
    }

    lastWrongEdge = -1;
    if (shouldAccept)
    {
        uf->unionSets(e.from, e.to);
        accepted[e.id] = true;
        edgeDecision[position] = DEC_ACCEPTED;
        acceptedCount = acceptedCount + 1;
        totalWeight = totalWeight + e.weight;
        lastMessage = "ACCEPTED " + graphPtr->getVertex(e.from).label + " - " +
            graphPtr->getVertex(e.to).label + " (weight " + to_string(e.weight) + "). Total weight = " + to_string(totalWeight) + ".";
    }
    else
    {
        edgeDecision[position] = DEC_REJECTED;
        lastMessage = "REJECTED " + graphPtr->getVertex(e.from).label + " - " +
            graphPtr->getVertex(e.to).label + " (same component root " + to_string(uf->find(e.from)) + ", avoids cycle).";
    }
    position = position + 1;

    int n = graphPtr->getVertexCount();
    if (n > 0 && acceptedCount == n - 1)
    {
        status = STATUS_WON;
        lastMessage = "Spanning tree complete! Total MST weight = " + to_string(totalWeight) + ".";
    }
    else if (position >= edgeTotal)
    {
        status = (n <= 1) ? STATUS_WON : STATUS_LOST;
    }

    return true;
}

bool KruskalGame::step()
{
    if (isFinished() || uf == nullptr || position >= edgeTotal)
    {
        return false;
    }
    Edge e = sorted[position];
    bool shouldAccept = (uf->find(e.from) != uf->find(e.to));
    return submitDecision(shouldAccept);
}

void KruskalGame::run()
{
    if (isFinished())
    {
        return;
    }
    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }
    while (!isFinished())
    {
        if (!step())
        {
            break;
        }
    }
}

LevelData* KruskalGame::getData() const { return data; }
const Graph* KruskalGame::getGraph() const { return graphPtr; }
int KruskalGame::getSortedEdgeCount() const { return edgeTotal; }
int KruskalGame::getSortedEdgeId(int p) const { return (p >= 0 && p < edgeTotal && sorted != nullptr) ? sorted[p].id : -1; }
Edge KruskalGame::getSortedEdge(int p) const { return (p >= 0 && p < edgeTotal && sorted != nullptr) ? sorted[p] : Edge(); }
int KruskalGame::getEdgeDecision(int p) const { return (p >= 0 && p < edgeTotal && edgeDecision != nullptr) ? edgeDecision[p] : DEC_PENDING; }
int KruskalGame::getCurrentPosition() const { return position; }
int KruskalGame::getCurrentEdgeId() const { return (isFinished() || sorted == nullptr || position >= edgeTotal) ? -1 : sorted[position].id; }
int KruskalGame::getComponentOf(int vertex) { return (uf != nullptr) ? uf->find(vertex) : -1; }
bool KruskalGame::isEdgeAccepted(int edgeId) const { return (edgeId >= 0 && edgeId < edgeTotal && accepted != nullptr) ? accepted[edgeId] : false; }
int KruskalGame::getAcceptedCount() const { return acceptedCount; }
int KruskalGame::getTotalWeight() const { return totalWeight; }
int KruskalGame::getLastWrongEdge() const { return lastWrongEdge; }
int KruskalGame::getStatus() const { return status; }
int KruskalGame::getStars() const { return (scoreManager != nullptr) ? scoreManager->calculateStars(status == STATUS_WON) : 0; }
int KruskalGame::getHeat() const { return (scoreManager != nullptr) ? scoreManager->getHeat() : 0; }
int KruskalGame::getMaxHeat() const { return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 1; }
int KruskalGame::getMistakes() const { return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0; }
bool KruskalGame::wasHelpUsed() const { return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false; }
string KruskalGame::getLastMessage() const { return lastMessage; }
ScoreManager& KruskalGame::getScore() { return *scoreManager; }

bool KruskalGame::isFinished() const
{
    if (status != STATUS_PLAYING) return true;
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted()) return true;
    if (graphPtr != nullptr && graphPtr->getVertexCount() > 0 && acceptedCount == graphPtr->getVertexCount() - 1) return true;
    return position >= edgeTotal;
}

bool KruskalGame::finish(int referenceWeight, string& reason)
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

    int* ids = new int[edgeTotal > 0 ? edgeTotal : 1];
    int count = 0;
    for (int i = 0; i < edgeTotal; i++)
    {
        if (accepted != nullptr && accepted[i])
        {
            ids[count++] = i;
        }
    }
    Validator validator;
    bool ok = validator.validateSpanningTree(const_cast<Graph*>(graphPtr), ids, count, totalWeight, reason);
    if (ok && totalWeight != referenceWeight)
    {
        reason = "valid tree but weight " + to_string(totalWeight) + " is not the reference " + to_string(referenceWeight);
        ok = false;
    }
    delete[] ids;
    return ok;
}
