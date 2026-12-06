#include "Level2_2.h"
using namespace std;

// ===================== BellmanRow =====================

void BellmanRow::initializeEmpty()
{
    vertexCount = 0;
    dist = nullptr;
    previous = nullptr;
    changed = nullptr;
    passNum = 0;
    edgeIdx = -1;
    relaxed = false;
    stepLabel = "";
    message = "";
}

void BellmanRow::clear()
{
    delete[] dist;
    dist = nullptr;

    delete[] previous;
    previous = nullptr;

    delete[] changed;
    changed = nullptr;

    vertexCount = 0;
}

void BellmanRow::allocate(int newVertexCount)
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

void BellmanRow::copyFrom(const BellmanRow& other)
{
    passNum = other.passNum;
    edgeIdx = other.edgeIdx;
    relaxed = other.relaxed;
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

BellmanRow& BellmanRow::operator=(const BellmanRow& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

BellmanRow::~BellmanRow()
{
    clear();
}

// ===================== Level2_2 =====================

void Level2_2::initializeEmpty()
{
    dataRoundA = nullptr;
    dataRoundB = nullptr;
    scoreManager = nullptr;
    round = 0;
    passNumber = 1;
    totalPasses = 4;
    edgeIndex = 0;
    stage = STAGE_PASSES;
    status = STATUS_PLAYING;
    vertexCount = 0;
    edgeCount = 0;
    dist = nullptr;
    previous = nullptr;
    edgeFeedback = nullptr;
    currentRoundHasNegCycle = false;
    checkPassRelaxedAny = false;
    roundAFinalDist = nullptr;
    roundAFinalPrev = nullptr;
    roundAVertexCount = 0;
    roundACompleted = false;
    roundBCompleted = false;
    history = nullptr;
    historyCount = 0;
    historyCapacity = 0;
    lastMessage = "";
}

void Level2_2::clearArrays()
{
    delete[] dist;
    dist = nullptr;

    delete[] previous;
    previous = nullptr;

    delete[] edgeFeedback;
    edgeFeedback = nullptr;

    delete[] roundAFinalDist;
    roundAFinalDist = nullptr;

    delete[] roundAFinalPrev;
    roundAFinalPrev = nullptr;
    roundAVertexCount = 0;

    delete[] history;
    history = nullptr;
    historyCount = 0;
    historyCapacity = 0;

    vertexCount = 0;
    edgeCount = 0;
}

void Level2_2::copyFrom(const Level2_2& other)
{
    dataRoundA = other.dataRoundA;
    dataRoundB = other.dataRoundB;
    scoreManager = other.scoreManager;
    round = other.round;
    passNumber = other.passNumber;
    totalPasses = other.totalPasses;
    edgeIndex = other.edgeIndex;
    stage = other.stage;
    status = other.status;
    currentRoundHasNegCycle = other.currentRoundHasNegCycle;
    checkPassRelaxedAny = other.checkPassRelaxedAny;
    roundACompleted = other.roundACompleted;
    roundBCompleted = other.roundBCompleted;
    lastMessage = other.lastMessage;

    if (other.vertexCount > 0 && other.dist != nullptr && other.previous != nullptr)
    {
        vertexCount = other.vertexCount;
        dist = new int[vertexCount];
        previous = new int[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            dist[i] = other.dist[i];
            previous[i] = other.previous[i];
        }
    }

    if (other.edgeCount > 0 && other.edgeFeedback != nullptr)
    {
        edgeCount = other.edgeCount;
        edgeFeedback = new int[edgeCount];
        for (int i = 0; i < edgeCount; i++)
        {
            edgeFeedback[i] = other.edgeFeedback[i];
        }
    }

    if (other.roundAVertexCount > 0 && other.roundAFinalDist != nullptr && other.roundAFinalPrev != nullptr)
    {
        roundAVertexCount = other.roundAVertexCount;
        roundAFinalDist = new int[roundAVertexCount];
        roundAFinalPrev = new int[roundAVertexCount];
        for (int i = 0; i < roundAVertexCount; i++)
        {
            roundAFinalDist[i] = other.roundAFinalDist[i];
            roundAFinalPrev[i] = other.roundAFinalPrev[i];
        }
    }

    if (other.historyCapacity > 0 && other.history != nullptr)
    {
        historyCapacity = other.historyCapacity;
        historyCount = other.historyCount;
        history = new BellmanRow[historyCapacity];
        for (int i = 0; i < historyCount; i++)
        {
            history[i] = other.history[i];
        }
    }
}

Level2_2& Level2_2::operator=(const Level2_2& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level2_2::~Level2_2()
{
    clearArrays();
}

void Level2_2::setLevelData(LevelData* newRoundA, LevelData* newRoundB)
{
    dataRoundA = newRoundA;
    dataRoundB = newRoundB;
}

void Level2_2::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

string Level2_2::formatDistText(int d) const
{
    if (d == INF)
    {
        return "INF";
    }
    return to_string(d);
}

void Level2_2::clearPassFeedback()
{
    if (edgeFeedback == nullptr)
    {
        return;
    }
    for (int i = 0; i < edgeCount; i++)
    {
        edgeFeedback[i] = BF_EDGE_NONE;
    }
}

void Level2_2::appendHistoryRow(const BellmanRow& newRow)
{
    if (historyCount >= historyCapacity)
    {
        int newCap = (historyCapacity > 0) ? historyCapacity * 2 : 16;
        BellmanRow* grown = new BellmanRow[newCap];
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

void Level2_2::beginRound(int newRound)
{
    round = newRound;
    passNumber = 1;
    edgeIndex = 0;
    stage = STAGE_PASSES;
    checkPassRelaxedAny = false;

    delete[] dist;
    dist = nullptr;
    delete[] previous;
    previous = nullptr;
    delete[] edgeFeedback;
    edgeFeedback = nullptr;
    delete[] history;
    history = nullptr;
    historyCount = 0;
    historyCapacity = 0;

    LevelData* curData = getCurrentData();
    if (curData == nullptr || curData->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = curData->getGraph();
    vertexCount = graph->getVertexCount();
    edgeCount = graph->getEdgeCount();
    totalPasses = vertexCount; // V - 1 passes + 1 final check pass = V passes

    dist = new int[vertexCount];
    previous = new int[vertexCount];

    // Slide 21 lines 1-2: initialize dist to INF, previous to -1, dist[source] = 0
    for (int v = 0; v < vertexCount; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
    }
    int src = curData->getSource();
    if (graph->hasVertex(src))
    {
        dist[src] = 0;
    }

    if (edgeCount > 0)
    {
        edgeFeedback = new int[edgeCount];
        clearPassFeedback();
    }

    // Compute reference negative-cycle result with GraphAlgorithms::bellmanFord
    GraphAlgorithms algos;
    int* refDist = new int[vertexCount];
    int* refPrev = new int[vertexCount];
    currentRoundHasNegCycle = algos.bellmanFord(graph, src, refDist, refPrev);
    delete[] refDist;
    delete[] refPrev;

    // Initial table row for this round
    BellmanRow initRow;
    initRow.allocate(vertexCount);
    for (int v = 0; v < vertexCount; v++)
    {
        initRow.dist[v] = dist[v];
        initRow.previous[v] = previous[v];
        initRow.changed[v] = (v == src);
    }
    initRow.passNum = 0;
    initRow.edgeIdx = -1;
    initRow.relaxed = false;
    initRow.stepLabel = "Init";
    initRow.message = (round == 0 ? "Round A started. " : "Round B (Toll Trap) started. ") +
        graph->getVertex(src).label + " is 0; all other districts are INF.";
    appendHistoryRow(initRow);
    lastMessage = initRow.message;
}

void Level2_2::start()
{
    clearArrays();
    status = STATUS_PLAYING;
    roundACompleted = false;
    roundBCompleted = false;

    if (dataRoundA == nullptr)
    {
        return;
    }

    // Heat comes only from mistakes (fixed non-negative budget, never route heat capacity)
    if (scoreManager != nullptr)
    {
        scoreManager->startAttempt(dataRoundA->getMaxHeat());
    }

    beginRound(0);
}

bool Level2_2::shouldRelaxCurrentEdge() const
{
    Graph* graph = getCurrentGraph();
    if (graph == nullptr || dist == nullptr || edgeIndex < 0 || edgeIndex >= edgeCount)
    {
        return false;
    }

    Edge e = graph->getEdge(edgeIndex);
    int u = e.from;
    int v = e.to;
    int w = e.weight;

    // Slide 21 guard: skip if dist[u] is INF; otherwise relax iff dist[u] + w < dist[v]
    if (dist[u] == INF)
    {
        return false;
    }
    return (dist[u] + w < dist[v]);
}

// check relax/skip decision on current edge and step to next edge/pass
int Level2_2::decide(bool playerRelax)
{
    if (status != STATUS_PLAYING || stage != STAGE_PASSES)
    {
        return ANSWER_WRONG;
    }

    LevelData* curData = getCurrentData();
    Graph* graph = getCurrentGraph();
    if (curData == nullptr || graph == nullptr || edgeIndex < 0 || edgeIndex >= edgeCount)
    {
        return ANSWER_WRONG;
    }

    Edge e = graph->getEdge(edgeIndex);
    int u = e.from;
    int v = e.to;
    int w = e.weight;
    string uLabel = graph->getVertex(u).label;
    string vLabel = graph->getVertex(v).label;

    bool should = shouldRelaxCurrentEdge();

    if (playerRelax != should)
    {
        if (edgeFeedback != nullptr)
        {
            edgeFeedback[edgeIndex] = BF_EDGE_WRONG;
        }
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(curData->getMistakePenalty());
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        if (should)
        {
            lastMessage = "Mistake: " + uLabel + " (" + to_string(dist[u]) + ") + (" + to_string(w) +
                ") = " + to_string(dist[u] + w) + " is less than " + formatDistText(dist[v]) +
                ", so you should RELAX " + uLabel + " -> " + vLabel + ".";
        }
        else if (dist[u] == INF)
        {
            lastMessage = "Mistake: " + uLabel + " is INF (not reached yet), so you must SKIP " +
                uLabel + " -> " + vLabel + ".";
        }
        else
        {
            lastMessage = "Mistake: " + uLabel + " (" + to_string(dist[u]) + ") + (" + to_string(w) +
                ") = " + to_string(dist[u] + w) + " is not less than " + formatDistText(dist[v]) +
                ", so you should SKIP " + uLabel + " -> " + vLabel + ".";
        }
        return ANSWER_WRONG;
    }

    // Correct decision
    int oldDist = dist[v];
    if (should)
    {
        // Slide 21 line 5: dist[v] = dist[u] + w; previous[v] = u
        dist[v] = dist[u] + w;
        previous[v] = u;
        if (edgeFeedback != nullptr)
        {
            edgeFeedback[edgeIndex] = BF_EDGE_RELAXED;
        }
        if (passNumber == totalPasses)
        {
            checkPassRelaxedAny = true;
        }
        lastMessage = uLabel + " (" + to_string(dist[u]) + ") + " + to_string(w) + " = " +
            to_string(dist[v]) + " is less than " + formatDistText(oldDist) + ", so " + vLabel +
            " becomes " + to_string(dist[v]) + ".";
    }
    else
    {
        if (edgeFeedback != nullptr)
        {
            edgeFeedback[edgeIndex] = BF_EDGE_SKIPPED;
        }
        if (dist[u] == INF)
        {
            lastMessage = uLabel + " is INF (unreached), so " + uLabel + " -> " + vLabel + " is skipped.";
        }
        else
        {
            lastMessage = uLabel + " (" + to_string(dist[u]) + ") + " + to_string(w) + " = " +
                to_string(dist[u] + w) + " is not less than " + formatDistText(oldDist) +
                ", so " + vLabel + " stays " + formatDistText(oldDist) + ".";
        }
    }

    BellmanRow row;
    row.allocate(vertexCount);
    for (int k = 0; k < vertexCount; k++)
    {
        row.dist[k] = dist[k];
        row.previous[k] = previous[k];
        row.changed[k] = (should && k == v);
    }
    row.passNum = passNumber;
    row.edgeIdx = edgeIndex;
    row.relaxed = should;
    row.stepLabel = "P" + to_string(passNumber) + " e" + to_string(edgeIndex);
    row.message = lastMessage;
    appendHistoryRow(row);

    // Advance to next street, next pass, or question stage
    edgeIndex++;
    if (edgeIndex >= edgeCount)
    {
        edgeIndex = 0;
        passNumber++;
        if (passNumber > totalPasses)
        {
            passNumber = totalPasses;
            stage = STAGE_QUESTION;
        }
        else
        {
            clearPassFeedback();
        }
    }

    return ANSWER_CORRECT;
}

// check negative cycle answer and move from round A to round B or finish
int Level2_2::answerNegativeCycle(bool playerSaysYes)
{
    if (status != STATUS_PLAYING || stage != STAGE_QUESTION)
    {
        return ANSWER_WRONG;
    }

    LevelData* curData = getCurrentData();
    if (curData == nullptr)
    {
        return ANSWER_WRONG;
    }

    if (playerSaysYes != currentRoundHasNegCycle)
    {
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(curData->getMistakePenalty());
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        lastMessage = currentRoundHasNegCycle
            ? "Incorrect: in the final check pass a street could still be relaxed, so a reachable negative cycle exists."
            : "Incorrect: no street could be relaxed in the final check pass, so there is no negative cycle.";
        return ANSWER_WRONG;
    }

    if (round == 0)
    {
        // Save Round A final distances before starting Round B
        delete[] roundAFinalDist;
        delete[] roundAFinalPrev;
        roundAVertexCount = vertexCount;
        roundAFinalDist = new int[roundAVertexCount];
        roundAFinalPrev = new int[roundAVertexCount];
        for (int i = 0; i < roundAVertexCount; i++)
        {
            roundAFinalDist[i] = dist[i];
            roundAFinalPrev[i] = previous[i];
        }
        roundACompleted = true;

        if (dataRoundB != nullptr)
        {
            beginRound(1);
        }
        else
        {
            status = STATUS_WON;
        }
    }
    else
    {
        roundBCompleted = true;
        status = STATUS_WON;
    }

    return ANSWER_CORRECT;
}

bool Level2_2::step()
{
    if (status != STATUS_PLAYING || stage != STAGE_PASSES)
    {
        return false;
    }

    bool should = shouldRelaxCurrentEdge();
    return decide(should) == ANSWER_CORRECT;
}

void Level2_2::run()
{
    if (status != STATUS_PLAYING || stage != STAGE_PASSES)
    {
        return;
    }

    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }

    while (status == STATUS_PLAYING && stage == STAGE_PASSES)
    {
        if (!step())
        {
            break;
        }
    }
}

LevelData* Level2_2::getRoundAData() const
{
    return dataRoundA;
}

LevelData* Level2_2::getRoundBData() const
{
    return dataRoundB;
}

LevelData* Level2_2::getCurrentData() const
{
    return (round == 0) ? dataRoundA : dataRoundB;
}

Graph* Level2_2::getCurrentGraph() const
{
    LevelData* cur = getCurrentData();
    return (cur != nullptr) ? cur->getGraph() : nullptr;
}

int Level2_2::getRound() const
{
    return round;
}

int Level2_2::getPassNumber() const
{
    return passNumber;
}

int Level2_2::getTotalPasses() const
{
    return totalPasses;
}

bool Level2_2::isFinalCheckPass() const
{
    return passNumber == totalPasses;
}

int Level2_2::getEdgeIndex() const
{
    return edgeIndex;
}

int Level2_2::getStage() const
{
    return stage;
}

int Level2_2::getStatus() const
{
    return status;
}

int Level2_2::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateStars(status == STATUS_WON);
}

int Level2_2::getHeat() const
{
    return (scoreManager != nullptr) ? scoreManager->getHeat() : 0;
}

int Level2_2::getMaxHeat() const
{
    return (scoreManager != nullptr) ? scoreManager->getMaxHeat() : 5;
}

int Level2_2::getMistakes() const
{
    return (scoreManager != nullptr) ? scoreManager->getMistakes() : 0;
}

bool Level2_2::wasHelpUsed() const
{
    return (scoreManager != nullptr) ? scoreManager->wasHelpUsed() : false;
}

int Level2_2::getVertexCount() const
{
    return vertexCount;
}

int Level2_2::getDist(int v) const
{
    if (v < 0 || v >= vertexCount || dist == nullptr)
    {
        return INF;
    }
    return dist[v];
}

int Level2_2::getPrevious(int v) const
{
    if (v < 0 || v >= vertexCount || previous == nullptr)
    {
        return -1;
    }
    return previous[v];
}

const int* Level2_2::getDistArray() const
{
    return dist;
}

const int* Level2_2::getPreviousArray() const
{
    return previous;
}

int Level2_2::getEdgeFeedback(int idx) const
{
    if (idx < 0 || idx >= edgeCount || edgeFeedback == nullptr)
    {
        return BF_EDGE_NONE;
    }
    return edgeFeedback[idx];
}

bool Level2_2::isRoundACompleted() const
{
    return roundACompleted;
}

bool Level2_2::isRoundBCompleted() const
{
    return roundBCompleted;
}

const int* Level2_2::getRoundAFinalDist() const
{
    return roundAFinalDist;
}

const int* Level2_2::getRoundAFinalPrev() const
{
    return roundAFinalPrev;
}

int Level2_2::getRoundAVertexCount() const
{
    return roundAVertexCount;
}

bool Level2_2::getCurrentRoundRefNegCycle() const
{
    return currentRoundHasNegCycle;
}

int Level2_2::getHistoryCount() const
{
    return historyCount;
}

const BellmanRow& Level2_2::getHistoryRow(int index) const
{
    return history[index];
}

string Level2_2::getLastMessage() const
{
    return lastMessage;
}
