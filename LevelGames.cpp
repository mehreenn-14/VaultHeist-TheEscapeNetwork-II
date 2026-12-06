#include "LevelGames.h"
#include "Validator.h"
#include "Bipartite_check.h"
#include "MinHeap.h"
using namespace std;

// ============================================================
//  Level 3.1 - Kruskal + Union-Find
// ============================================================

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

// ============================================================
//  Level 3.2 - Prim
// ============================================================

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

// ============================================================
//  Level 4.1 - Kahn / Topological Sort
// ============================================================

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

// ============================================================
//  Level 4.2 - Bipartite Check
// ============================================================

void BipartiteGame::initializeEmpty()
{
    dataRoundA = nullptr;
    dataRoundB = nullptr;
    graphPtr = nullptr;
    scoreManager = &ownedScore;
    round = 0;
    vertexCount = 0;
    color = nullptr;
    solved = false;
    conflictEdgeId = -1;
    bfsQueue = nullptr;
    bfsFront = 0;
    bfsRear = 0;
    roundAColors = nullptr;
    roundAColorCount = 0;
    roundACompleted = false;
    roundBCompleted = false;
    status = STATUS_PLAYING;
    lastMessage = "";
}

void BipartiteGame::clearArrays()
{
    delete[] color;
    color = nullptr;

    delete[] bfsQueue;
    bfsQueue = nullptr;

    delete[] roundAColors;
    roundAColors = nullptr;

    vertexCount = 0;
    bfsFront = 0;
    bfsRear = 0;
    roundAColorCount = 0;
}

void BipartiteGame::copyFrom(const BipartiteGame& other)
{
    dataRoundA = other.dataRoundA;
    dataRoundB = other.dataRoundB;
    graphPtr = other.graphPtr;
    ownedScore = other.ownedScore;
    scoreManager = (other.scoreManager == &other.ownedScore || other.scoreManager == nullptr)
        ? &ownedScore : other.scoreManager;
    round = other.round;
    vertexCount = other.vertexCount;
    solved = other.solved;
    conflictEdgeId = other.conflictEdgeId;
    bfsFront = other.bfsFront;
    bfsRear = other.bfsRear;
    roundAColorCount = other.roundAColorCount;
    roundACompleted = other.roundACompleted;
    roundBCompleted = other.roundBCompleted;
    status = other.status;
    lastMessage = other.lastMessage;

    if (vertexCount > 0)
    {
        if (other.color != nullptr)
        {
            color = new int[vertexCount];
            for (int i = 0; i < vertexCount; i++) color[i] = other.color[i];
        }
        if (other.bfsQueue != nullptr)
        {
            bfsQueue = new int[vertexCount];
            for (int i = 0; i < vertexCount; i++) bfsQueue[i] = other.bfsQueue[i];
        }
    }
    if (roundAColorCount > 0 && other.roundAColors != nullptr)
    {
        roundAColors = new int[roundAColorCount];
        for (int i = 0; i < roundAColorCount; i++) roundAColors[i] = other.roundAColors[i];
    }
}

BipartiteGame::BipartiteGame()
{
    initializeEmpty();
}

BipartiteGame::BipartiteGame(const Graph& g)
{
    initializeEmpty();
    if (scoreManager != nullptr) scoreManager->startAttempt(4);
    beginRound(0, &g);
}

BipartiteGame::BipartiteGame(const BipartiteGame& other)
{
    initializeEmpty();
    copyFrom(other);
}

BipartiteGame& BipartiteGame::operator=(const BipartiteGame& other)
{
    if (this == &other) return *this;
    clearArrays();
    copyFrom(other);
    return *this;
}

BipartiteGame::~BipartiteGame()
{
    clearArrays();
}

void BipartiteGame::beginRound(int newRound, const Graph* g)
{
    delete[] color;
    delete[] bfsQueue;
    color = nullptr;
    bfsQueue = nullptr;

    round = newRound;
    graphPtr = g;
    solved = false;
    conflictEdgeId = -1;
    bfsFront = 0;
    bfsRear = 0;

    if (g == nullptr)
    {
        vertexCount = 0;
        return;
    }

    vertexCount = g->getVertexCount();
    int allocN = (vertexCount > 0) ? vertexCount : 1;
    color = new int[allocN];
    bfsQueue = new int[allocN];
    for (int i = 0; i < vertexCount; i++)
    {
        color[i] = -1;
        bfsQueue[i] = -1;
    }

    lastMessage = (round == 0)
        ? "Round A: Click crew nodes to assign Red/Blue teams with no same-team conflict edge, then press SUBMIT."
        : "Round B: Assign teams or inspect for an odd-cycle conflict and press NOT BIPARTITE.";
}

void BipartiteGame::setLevelData(LevelData* newRoundA, LevelData* newRoundB)
{
    dataRoundA = newRoundA;
    dataRoundB = newRoundB;
}

void BipartiteGame::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = (newScoreManager != nullptr) ? newScoreManager : &ownedScore;
}

void BipartiteGame::start()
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

void BipartiteGame::recordMistake()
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

void BipartiteGame::advanceAfterRoundWin()
{
    if (round == 0)
    {
        delete[] roundAColors;
        roundAColorCount = vertexCount;
        roundAColors = (roundAColorCount > 0) ? new int[roundAColorCount] : nullptr;
        for (int i = 0; i < roundAColorCount; i++)
        {
            roundAColors[i] = color[i];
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
    solved = true;
    status = STATUS_WON;
}

void BipartiteGame::toggleVertexColor(int v)
{
    if (status != STATUS_PLAYING || v < 0 || v >= vertexCount || color == nullptr) return;
    if (color[v] == -1) color[v] = 0;
    else if (color[v] == 0) color[v] = 1;
    else color[v] = -1;

    string team = (color[v] == 0) ? "Team Red (0)" : ((color[v] == 1) ? "Team Blue (1)" : "Unassigned");
    if (graphPtr != nullptr)
    {
        lastMessage = graphPtr->getVertex(v).label + " set to " + team + ".";
    }
}

void BipartiteGame::setColor(int v, int c)
{
    if (v >= 0 && v < vertexCount && color != nullptr && c >= -1 && c <= 1)
    {
        color[v] = c;
    }
}

int BipartiteGame::getColor(int v) const
{
    return (v >= 0 && v < vertexCount && color != nullptr) ? color[v] : -1;
}

int BipartiteGame::getRound() const { return round; }
LevelData* BipartiteGame::getRoundAData() const { return dataRoundA; }
LevelData* BipartiteGame::getRoundBData() const { return dataRoundB; }
LevelData* BipartiteGame::getCurrentData() const { return (round == 0) ? dataRoundA : dataRoundB; }
const Graph* BipartiteGame::getCurrentGraph() const { return graphPtr; }
bool BipartiteGame::isRoundACompleted() const { return roundACompleted; }
bool BipartiteGame::isRoundBCompleted() const { return roundBCompleted; }
const int* BipartiteGame::getRoundAColors() const { return roundAColors; }
int BipartiteGame::getRoundAColorCount() const { return roundAColorCount; }

int BipartiteGame::getColoredCount() const
{
    int cnt = 0;
    for (int i = 0; i < vertexCount; i++)
    {
        if (color != nullptr && color[i] != -1) cnt++;
    }
    return cnt;
}

int BipartiteGame::getConflictEdgeId() const { return conflictEdgeId; }

bool BipartiteGame::isEdgeConflict(int edgeIndex) const
{
    if (graphPtr == nullptr || color == nullptr || edgeIndex < 0 || edgeIndex >= graphPtr->getEdgeCount()) return false;
    Edge e = graphPtr->getEdge(edgeIndex);
    return (color[e.from] != -1 && color[e.from] == color[e.to]);
}

int BipartiteGame::getStatus() const { return status; }
int BipartiteGame::getStars() const { return (scoreManager != nullptr) ? scoreManager->calculateStars(status == STATUS_WON) : 0; }
int BipartiteGame::getHeat() const { return (scoreManager != nullptr) ? scoreManager->getHeat() : 0; }
int BipartiteGame::getMaxHeat() const { return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 1; }
int BipartiteGame::getMistakes() const { return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0; }
bool BipartiteGame::wasHelpUsed() const { return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false; }
string BipartiteGame::getLastMessage() const { return lastMessage; }
ScoreManager& BipartiteGame::getScore() { return *scoreManager; }

bool BipartiteGame::isFinished() const
{
    if (status != STATUS_PLAYING) return true;
    return solved || (scoreManager != nullptr && scoreManager->isBudgetExhausted());
}

bool BipartiteGame::submitColoring(string& reason)
{
    if (status != STATUS_PLAYING || graphPtr == nullptr || color == nullptr)
    {
        reason = "level already finished";
        return false;
    }
    for (int i = 0; i < vertexCount; i++)
    {
        if (color[i] == -1)
        {
            reason = graphPtr->getVertex(i).label + " has no team yet (assign all nodes first).";
            lastMessage = reason;
            return false; // incomplete: no penalty
        }
    }

    Validator validator;
    if (validator.validateBipartiteColoring(const_cast<Graph*>(graphPtr), color, reason))
    {
        lastMessage = "Valid two-colouring confirmed!";
        advanceAfterRoundWin();
        return true;
    }

    recordMistake();
    lastMessage = "Conflict: " + reason;
    return false;
}

bool BipartiteGame::claimNotBipartite()
{
    if (status != STATUS_PLAYING || graphPtr == nullptr) return false;

    BipartiteResult res;
    StepLog scratch;
    runBipartiteCheck(*graphPtr, res, scratch);
    Validator validator;
    int brute = validator.bruteForceBipartite(const_cast<Graph*>(graphPtr));
    bool reallyNot = !res.isBipartite && (brute != 1);

    if (reallyNot)
    {
        conflictEdgeId = res.conflictEdgeId;
        lastMessage = "Confirmed! An odd cycle makes two-team assignment impossible.";
        advanceAfterRoundWin();
        return true;
    }

    recordMistake();
    lastMessage = "Wrong: this graph IS bipartite - a valid 2-team split exists!";
    return false;
}

bool BipartiteGame::step()
{
    if (status != STATUS_PLAYING || graphPtr == nullptr || color == nullptr) return false;

    // Step through BFS two-colouring one vertex at a time
    while (bfsFront < bfsRear)
    {
        int u = bfsQueue[bfsFront];
        bool coloredNeighbor = false;
        int E = graphPtr->getEdgeCount();
        for (int i = 0; i < E; i++)
        {
            Edge e = graphPtr->getEdge(i);
            int v = -1;
            if (e.from == u) v = e.to;
            else if (e.to == u) v = e.from;
            if (v < 0) continue;

            if (color[v] == -1)
            {
                color[v] = (color[u] == 0) ? 1 : 0;
                if (bfsRear < vertexCount) bfsQueue[bfsRear++] = v;
                lastMessage = "BFS coloured " + graphPtr->getVertex(v).label + " as " +
                    (color[v] == 0 ? "Team Red (0)" : "Team Blue (1)") + ".";
                coloredNeighbor = true;
                break;
            }
            else if (color[v] == color[u])
            {
                conflictEdgeId = e.id;
                return claimNotBipartite();
            }
        }
        if (coloredNeighbor) return true;
        bfsFront++;
    }

    // Start BFS on next uncoloured component
    for (int startV = 0; startV < vertexCount; startV++)
    {
        if (color[startV] == -1)
        {
            color[startV] = 0;
            bfsFront = 0;
            bfsRear = 0;
            bfsQueue[bfsRear++] = startV;
            lastMessage = "BFS started at " + graphPtr->getVertex(startV).label + " = Team Red (0).";
            return true;
        }
    }

    string reason;
    return submitColoring(reason);
}

void BipartiteGame::run()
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

bool BipartiteGame::finish(string& reason)
{
    if (scoreManager != nullptr && scoreManager->isBudgetExhausted())
    {
        reason = "Heat reached the limit";
        return false;
    }
    if (!solved && status != STATUS_WON)
    {
        reason = "not solved yet";
        return false;
    }
    reason = "OK";
    return true;
}
