#include "levels/Level4_2.h"
#include "engine/Validator.h"
#include "core/GraphAlgorithms.h"
using namespace std;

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
            return false;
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
