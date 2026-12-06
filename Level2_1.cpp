#include "Level2_1.h"
using namespace std;

// ===================== DijkstraRow =====================

void DijkstraRow::initializeEmpty()
{
    vertexCount = 0;
    dist = nullptr;
    previous = nullptr;
    changed = nullptr;
    settledVertex = -1;
    stepLabel = "";
    message = "";
}

void DijkstraRow::clear()
{
    delete[] dist;
    dist = nullptr;

    delete[] previous;
    previous = nullptr;

    delete[] changed;
    changed = nullptr;

    vertexCount = 0;
}

void DijkstraRow::allocate(int newVertexCount)
{
    clear();
    if (newVertexCount <= 0)
    {
        return;
    }

    vertexCount = newVertexCount;
    dist = new int[vertexCount];
    previous = new int[vertexCount];
    changed = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        dist[i] = INF;
        previous[i] = -1;
        changed[i] = false;
    }
}

void DijkstraRow::copyFrom(const DijkstraRow& other)
{
    settledVertex = other.settledVertex;
    stepLabel = other.stepLabel;
    message = other.message;

    if (other.vertexCount > 0 && other.dist != nullptr && other.previous != nullptr && other.changed != nullptr)
    {
        allocate(other.vertexCount);
        for (int i = 0; i < vertexCount; i++)
        {
            dist[i] = other.dist[i];
            previous[i] = other.previous[i];
            changed[i] = other.changed[i];
        }
    }
}

DijkstraRow& DijkstraRow::operator=(const DijkstraRow& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

DijkstraRow::~DijkstraRow()
{
    clear();
}

// ===================== Level2_1 =====================

void Level2_1::initializeEmpty()
{
    data = nullptr;
    scoreManager = nullptr;
    phase = PHASE_DIJKSTRA;
    status = STATUS_PLAYING;
    vertexCount = 0;
    optimalCost = 0;
    dist = nullptr;
    previous = nullptr;
    inQ = nullptr;
    currentVertex = 0;
    routeCost = 0;
    playerRoute = nullptr;
    routeLength = 0;
    routeCapacity = 0;
    routeEdges = nullptr;
    routeEdgeCount = 0;
    routeEdgeCapacity = 0;
    history = nullptr;
    historyCount = 0;
    historyCapacity = 0;
    lastWrongVertex = -1;
    lastSettledVertex = -1;
    lastMessage = "";
}

void Level2_1::clearArrays()
{
    delete[] dist;
    dist = nullptr;

    delete[] previous;
    previous = nullptr;

    delete[] inQ;
    inQ = nullptr;

    delete[] playerRoute;
    playerRoute = nullptr;
    routeLength = 0;
    routeCapacity = 0;

    delete[] routeEdges;
    routeEdges = nullptr;
    routeEdgeCount = 0;
    routeEdgeCapacity = 0;

    delete[] history;
    history = nullptr;
    historyCount = 0;
    historyCapacity = 0;

    vertexCount = 0;
}

void Level2_1::copyFrom(const Level2_1& other)
{
    data = other.data;
    scoreManager = other.scoreManager;
    phase = other.phase;
    status = other.status;
    optimalCost = other.optimalCost;
    currentVertex = other.currentVertex;
    routeCost = other.routeCost;
    lastWrongVertex = other.lastWrongVertex;
    lastSettledVertex = other.lastSettledVertex;
    lastMessage = other.lastMessage;

    if (other.vertexCount > 0 && other.dist != nullptr && other.previous != nullptr && other.inQ != nullptr)
    {
        vertexCount = other.vertexCount;
        dist = new int[vertexCount];
        previous = new int[vertexCount];
        inQ = new bool[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            dist[i] = other.dist[i];
            previous[i] = other.previous[i];
            inQ[i] = other.inQ[i];
        }
    }

    if (other.routeCapacity > 0 && other.playerRoute != nullptr)
    {
        routeCapacity = other.routeCapacity;
        routeLength = other.routeLength;
        playerRoute = new int[routeCapacity];
        for (int i = 0; i < routeLength; i++)
        {
            playerRoute[i] = other.playerRoute[i];
        }
    }

    if (other.routeEdgeCapacity > 0 && other.routeEdges != nullptr)
    {
        routeEdgeCapacity = other.routeEdgeCapacity;
        routeEdgeCount = other.routeEdgeCount;
        routeEdges = new int[routeEdgeCapacity];
        for (int i = 0; i < routeEdgeCount; i++)
        {
            routeEdges[i] = other.routeEdges[i];
        }
    }

    if (other.historyCapacity > 0 && other.history != nullptr)
    {
        historyCapacity = other.historyCapacity;
        historyCount = other.historyCount;
        history = new DijkstraRow[historyCapacity];
        for (int i = 0; i < historyCount; i++)
        {
            history[i] = other.history[i];
        }
    }
}

Level2_1& Level2_1::operator=(const Level2_1& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level2_1::~Level2_1()
{
    clearArrays();
}

void Level2_1::setLevelData(LevelData* newData)
{
    data = newData;
}

void Level2_1::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

void Level2_1::appendHistoryRow(const DijkstraRow& newRow)
{
    if (historyCount >= historyCapacity)
    {
        int newCap = (historyCapacity > 0) ? historyCapacity * 2 : 8;
        DijkstraRow* grown = new DijkstraRow[newCap];
        for (int i = 0; i < historyCount; i++)
        {
            grown[i] = history[i];
        }
        delete[] history;
        history = grown;
        historyCapacity = newCap;
    }

    history[historyCount] = newRow;
    historyCount++;
}

void Level2_1::appendRouteStep(int nextVertex, int edgeIndex)
{
    if (routeLength >= routeCapacity)
    {
        int newCap = (routeCapacity > 0) ? routeCapacity * 2 : 16;
        int* grown = new int[newCap];
        for (int i = 0; i < routeLength; i++)
        {
            grown[i] = playerRoute[i];
        }
        delete[] playerRoute;
        playerRoute = grown;
        routeCapacity = newCap;
    }
    playerRoute[routeLength] = nextVertex;
    routeLength++;

    if (edgeIndex >= 0)
    {
        if (routeEdgeCount >= routeEdgeCapacity)
        {
            int newCap = (routeEdgeCapacity > 0) ? routeEdgeCapacity * 2 : 16;
            int* grown = new int[newCap];
            for (int i = 0; i < routeEdgeCount; i++)
            {
                grown[i] = routeEdges[i];
            }
            delete[] routeEdges;
            routeEdges = grown;
            routeEdgeCapacity = newCap;
        }
        routeEdges[routeEdgeCount] = edgeIndex;
        routeEdgeCount++;
    }
}

string Level2_1::formatDistText(int d) const
{
    if (d == INF)
    {
        return "INF";
    }
    return to_string(d);
}

bool Level2_1::hasReachableInQ() const
{
    for (int v = 0; v < vertexCount; v++)
    {
        if (inQ[v] && dist[v] != INF)
        {
            return true;
        }
    }
    return false;
}

int Level2_1::findMinInQVertex() const
{
    int bestV = -1;
    int bestDist = INF;
    for (int v = 0; v < vertexCount; v++)
    {
        if (inQ[v] && dist[v] != INF && dist[v] < bestDist)
        {
            bestDist = dist[v];
            bestV = v;
        }
    }
    return bestV;
}

bool Level2_1::findBestOutEdge(int fromV, int toV, int& outEdgeIdx, int& outWeight) const
{
    if (data == nullptr || data->getGraph() == nullptr)
    {
        return false;
    }
    Graph* graph = data->getGraph();
    bool found = false;
    int bestIdx = -1;
    int bestW = INF;

    int outCount = graph->getOutCount(fromV);
    for (int i = 0; i < outCount; i++)
    {
        if (graph->getOutNeighbour(fromV, i) == toV)
        {
            int eIdx = graph->getOutEdgeIndex(fromV, i);
            int w = graph->getEdge(eIdx).weight;
            if (!found || w < bestW)
            {
                bestW = w;
                bestIdx = eIdx;
                found = true;
            }
        }
    }

    if (found)
    {
        outEdgeIdx = bestIdx;
        outWeight = bestW;
    }
    return found;
}

void Level2_1::start()
{
    clearArrays();

    phase = PHASE_DIJKSTRA;
    status = STATUS_PLAYING;
    lastWrongVertex = -1;
    lastSettledVertex = -1;
    routeCost = 0;
    lastMessage = "";

    if (data == nullptr || data->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    vertexCount = graph->getVertexCount();
    int src = data->getSource();
    optimalCost = data->getExpectedOptimalCost();

    dist = new int[vertexCount];
    previous = new int[vertexCount];
    inQ = new bool[vertexCount];

    // Slide 14 lines 2-6: dist all INF, previous undefined (-1), Q contains all nodes, dist[source] = 0
    for (int v = 0; v < vertexCount; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
        inQ[v] = true;
    }
    if (graph->hasVertex(src))
    {
        dist[src] = 0;
    }

    currentVertex = src;
    routeCapacity = 16;
    playerRoute = new int[routeCapacity];
    playerRoute[0] = src;
    routeLength = 1;

    routeEdgeCapacity = 16;
    routeEdges = new int[routeEdgeCapacity];
    routeEdgeCount = 0;

    if (scoreManager != nullptr)
    {
        int heatCap = scoreManager->calculateRouteHeatCapacity(optimalCost);
        scoreManager->startAttempt(heatCap);
    }

    // Initial table row
    DijkstraRow initRow;
    initRow.allocate(vertexCount);
    for (int v = 0; v < vertexCount; v++)
    {
        initRow.dist[v] = dist[v];
        initRow.previous[v] = previous[v];
        initRow.changed[v] = (v == src);
    }
    initRow.settledVertex = -1;
    initRow.stepLabel = "Init";
    initRow.message = "Initialised: " + graph->getVertex(src).label + " distance is 0; all other districts are INF.";
    appendHistoryRow(initRow);
    lastMessage = initRow.message;
}

// settle closest unsettled node in phase 1, or drive clicked edge in phase 2
int Level2_1::pickVertex(int u)
{
    if (status != STATUS_PLAYING || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }

    Graph* graph = data->getGraph();
    if (!graph->hasVertex(u))
    {
        return ANSWER_WRONG;
    }

    if (phase == PHASE_DIJKSTRA)
    {
        // Find smallest distance among unsettled vertices in Q with finite distance
        int minDist = INF;
        for (int v = 0; v < vertexCount; v++)
        {
            if (inQ[v] && dist[v] != INF && dist[v] < minDist)
            {
                minDist = dist[v];
            }
        }

        // Accept any vertex tied for the smallest finite distance in Q
        if (!inQ[u] || dist[u] == INF || dist[u] != minDist)
        {
            lastWrongVertex = u;
            if (scoreManager != nullptr)
            {
                scoreManager->addMistake(data->getMistakePenalty());
                if (scoreManager->isBudgetExhausted())
                {
                    status = STATUS_LOST;
                }
            }
            lastMessage = "Wrong pick: " + graph->getVertex(u).label + " is not the unsettled district with the smallest distance.";
            return ANSWER_WRONG;
        }

        // Slide 14 lines 8-9: remove u from Q (settle u)
        lastWrongVertex = -1;
        inQ[u] = false;
        lastSettledVertex = u;

        string uLabel = graph->getVertex(u).label;
        int outCount = graph->getOutCount(u);

        if (outCount == 0)
        {
            DijkstraRow row;
            row.allocate(vertexCount);
            for (int k = 0; k < vertexCount; k++)
            {
                row.dist[k] = dist[k];
                row.previous[k] = previous[k];
                row.changed[k] = false;
            }
            row.settledVertex = u;
            row.stepLabel = "Settle " + to_string(u);
            row.message = "Settling " + uLabel + " (" + to_string(dist[u]) + "). No outgoing streets to check.";
            appendHistoryRow(row);
            lastMessage = row.message;
        }
        else
        {
            // Slide 14 lines 10-14: relax every outgoing street (u -> v) and record one row + message per street
            string combinedMsg = "";
            for (int i = 0; i < outCount; i++)
            {
                int v = graph->getOutNeighbour(u, i);
                int edgeIdx = graph->getOutEdgeIndex(u, i);
                int w = graph->getEdge(edgeIdx).weight;
                string vLabel = graph->getVertex(v).label;

                int oldDist = dist[v];
                int alt = dist[u] + w;
                bool improved = (alt < dist[v]);

                if (improved)
                {
                    dist[v] = alt;
                    previous[v] = u;
                }

                string streetMsg = "Settling " + uLabel + " (" + to_string(dist[u]) + "). Checking " +
                    uLabel + " to " + vLabel + ": " + to_string(dist[u]) + " + " + to_string(w) +
                    " = " + to_string(alt);
                if (improved)
                {
                    streetMsg += " is less than " + formatDistText(oldDist) + ", so " + vLabel +
                        " is now " + to_string(alt) + " (from " + uLabel + ").";
                }
                else
                {
                    streetMsg += " is not less than " + formatDistText(oldDist) + ", so " + vLabel +
                        " stays " + formatDistText(oldDist) + ".";
                }

                DijkstraRow row;
                row.allocate(vertexCount);
                for (int k = 0; k < vertexCount; k++)
                {
                    row.dist[k] = dist[k];
                    row.previous[k] = previous[k];
                    row.changed[k] = (improved && k == v);
                }
                row.settledVertex = u;
                row.stepLabel = to_string(u) + "->" + to_string(v);
                row.message = streetMsg;
                appendHistoryRow(row);

                if (improved || combinedMsg == "")
                {
                    combinedMsg = streetMsg;
                }
            }
            lastMessage = combinedMsg;
        }

        // Transition to route phase once no unsettled vertex has finite distance
        if (!hasReachableInQ())
        {
            phase = PHASE_ROUTE;
            currentVertex = data->getSource();
            routeCost = 0;
            routeLength = 1;
            playerRoute[0] = currentVertex;
            routeEdgeCount = 0;
            lastMessage = "All reachable districts are settled! Now drive from " +
                graph->getVertex(data->getSource()).label + " to " +
                graph->getVertex(data->getTarget()).label + ".";
        }

        return ANSWER_CORRECT;
    }

    // PHASE_ROUTE: move along a real outgoing street (one-way respected)
    int edgeIdx = -1;
    int edgeCost = 0;
    if (!findBestOutEdge(currentVertex, u, edgeIdx, edgeCost))
    {
        lastWrongVertex = u;
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(data->getMistakePenalty());
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        lastMessage = "No direct street from " + graph->getVertex(currentVertex).label +
            " to " + graph->getVertex(u).label + " (check one-way arrows).";
        return ANSWER_WRONG;
    }

    lastWrongVertex = -1;
    string prevLabel = graph->getVertex(currentVertex).label;
    string nextLabel = graph->getVertex(u).label;

    routeCost += edgeCost;
    if (scoreManager != nullptr)
    {
        scoreManager->addHeat(edgeCost);
    }
    appendRouteStep(u, edgeIdx);
    currentVertex = u;

    lastMessage = "Drove " + prevLabel + " to " + nextLabel + " (cost +" + to_string(edgeCost) +
        ", route total " + to_string(routeCost) + ").";

    if (scoreManager != nullptr && scoreManager->isBudgetExhausted())
    {
        status = STATUS_LOST;
    }
    else if (currentVertex == data->getTarget())
    {
        status = STATUS_WON;
    }

    return ANSWER_CORRECT;
}

bool Level2_1::step()
{
    if (status != STATUS_PLAYING || phase != PHASE_DIJKSTRA)
    {
        return false;
    }

    int nextU = findMinInQVertex();
    if (nextU < 0)
    {
        return false;
    }

    return pickVertex(nextU) == ANSWER_CORRECT;
}

void Level2_1::run()
{
    if (status != STATUS_PLAYING || phase != PHASE_DIJKSTRA)
    {
        return;
    }

    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }

    while (status == STATUS_PLAYING && phase == PHASE_DIJKSTRA)
    {
        if (!step())
        {
            break;
        }
    }
}

void Level2_1::clearLastWrong()
{
    lastWrongVertex = -1;
}

LevelData* Level2_1::getData() const
{
    return data;
}

int Level2_1::getPhase() const
{
    return phase;
}

int Level2_1::getStatus() const
{
    return status;
}

int Level2_1::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateRouteStars(routeCost, optimalCost, status == STATUS_WON);
}

int Level2_1::getHeat() const
{
    return (scoreManager != nullptr) ? scoreManager->getHeat() : 0;
}

int Level2_1::getMaxHeat() const
{
    return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 1;
}

int Level2_1::getMistakes() const
{
    return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0;
}

bool Level2_1::wasHelpUsed() const
{
    return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false;
}

int Level2_1::getSource() const
{
    return (data != nullptr) ? data->getSource() : 0;
}

int Level2_1::getTarget() const
{
    return (data != nullptr) ? data->getTarget() : 0;
}

int Level2_1::getOptimalCost() const
{
    return optimalCost;
}

int Level2_1::getCurrentVertex() const
{
    return currentVertex;
}

int Level2_1::getRouteCost() const
{
    return routeCost;
}

int Level2_1::getVertexCount() const
{
    return vertexCount;
}

const int* Level2_1::getDistArray() const
{
    return dist;
}

const int* Level2_1::getPreviousArray() const
{
    return previous;
}

int Level2_1::getDist(int v) const
{
    if (v < 0 || v >= vertexCount || dist == nullptr)
    {
        return INF;
    }
    return dist[v];
}

int Level2_1::getPrevious(int v) const
{
    if (v < 0 || v >= vertexCount || previous == nullptr)
    {
        return -1;
    }
    return previous[v];
}

bool Level2_1::isInQ(int v) const
{
    if (v < 0 || v >= vertexCount || inQ == nullptr)
    {
        return false;
    }
    return inQ[v];
}

bool Level2_1::isSettled(int v) const
{
    if (v < 0 || v >= vertexCount || inQ == nullptr)
    {
        return false;
    }
    return !inQ[v];
}

const int* Level2_1::getPlayerRoute() const
{
    return playerRoute;
}

int Level2_1::getRouteLength() const
{
    return routeLength;
}

int Level2_1::getRouteEdgeCount() const
{
    return routeEdgeCount;
}

int Level2_1::getRouteEdge(int index) const
{
    if (index < 0 || index >= routeEdgeCount || routeEdges == nullptr)
    {
        return -1;
    }
    return routeEdges[index];
}

int Level2_1::getEdgeWalkOrder(int edgeIndex) const
{
    if (routeEdges == nullptr)
    {
        return 0;
    }
    // Return 1-based step number (latest if walked more than once)
    for (int i = routeEdgeCount - 1; i >= 0; i--)
    {
        if (routeEdges[i] == edgeIndex)
        {
            return i + 1;
        }
    }
    return 0;
}

int Level2_1::getHistoryCount() const
{
    return historyCount;
}

const DijkstraRow& Level2_1::getHistoryRow(int index) const
{
    return history[index];
}

int Level2_1::getLastWrongVertex() const
{
    return lastWrongVertex;
}

int Level2_1::getLastSettledVertex() const
{
    return lastSettledVertex;
}

string Level2_1::getLastMessage() const
{
    return lastMessage;
}
