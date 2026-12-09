#include "levels/Level5_1.h"
using namespace std;

void Level5_1::initializeEmpty()
{
    data = nullptr;
    scoreManager = nullptr;
    phase = PHASE_NUMBER;
    status = STATUS_PLAYING;
    vertexCount = 0;
    edgeCount = 0;
    cutResult = nullptr;
    eventsShown = 0;
    selectedEdge = nullptr;
    selectedVertex = nullptr;
    lastSubmitWrong = false;
    lastMessage = "";
}

void Level5_1::clearArrays()
{
    delete cutResult;
    cutResult = nullptr;

    delete[] selectedEdge;
    selectedEdge = nullptr;

    delete[] selectedVertex;
    selectedVertex = nullptr;

    vertexCount = 0;
    edgeCount = 0;
}

void Level5_1::copyFrom(const Level5_1& other)
{
    data = other.data;
    scoreManager = other.scoreManager;
    phase = other.phase;
    status = other.status;
    vertexCount = other.vertexCount;
    edgeCount = other.edgeCount;
    eventsShown = other.eventsShown;
    lastSubmitWrong = other.lastSubmitWrong;
    lastMessage = other.lastMessage;

    if (other.cutResult != nullptr)
    {
        cutResult = new CutResult(*(other.cutResult));
    }
    if (edgeCount > 0 && other.selectedEdge != nullptr)
    {
        selectedEdge = new bool[edgeCount];
        for (int i = 0; i < edgeCount; i++)
        {
            selectedEdge[i] = other.selectedEdge[i];
        }
    }
    if (vertexCount > 0 && other.selectedVertex != nullptr)
    {
        selectedVertex = new bool[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            selectedVertex[i] = other.selectedVertex[i];
        }
    }
}

Level5_1& Level5_1::operator=(const Level5_1& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level5_1::~Level5_1()
{
    clearArrays();
}

void Level5_1::setLevelData(LevelData* newData)
{
    data = newData;
}

void Level5_1::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

void Level5_1::start()
{
    clearArrays();
    phase = PHASE_NUMBER;
    status = STATUS_PLAYING;
    eventsShown = 0;
    lastSubmitWrong = false;
    lastMessage = "Press STEP to replay each DFS event, or RUN to number all districts.";

    if (data == nullptr || data->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    vertexCount = graph->getVertexCount();
    edgeCount = graph->getEdgeCount();

    // Compute the reference DFS discovery/low-link result once
    cutResult = new CutResult(vertexCount, edgeCount);
    GraphAlgorithms algos;
    algos.findCutPoints(graph, *cutResult);

    if (edgeCount > 0)
    {
        selectedEdge = new bool[edgeCount];
        for (int i = 0; i < edgeCount; i++)
        {
            selectedEdge[i] = false;
        }
    }

    if (vertexCount > 0)
    {
        selectedVertex = new bool[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            selectedVertex[i] = false;
        }
    }

    if (scoreManager != nullptr)
    {
        int mh = data->getMaxHeat();
        if (mh <= 0)
        {
            mh = 4;
        }
        scoreManager->startAttempt(mh);
    }
}

// step through recorded DFS discover/finish events
bool Level5_1::step()
{
    if (status != STATUS_PLAYING || phase != PHASE_NUMBER || cutResult == nullptr)
    {
        return false;
    }

    int totalEvents = cutResult->getEventCount();
    if (eventsShown >= totalEvents)
    {
        phase = PHASE_BRIDGES;
        return false;
    }

    // Advance replay by one DFS event (free, no star cap)
    int kind = cutResult->getEventKind(eventsShown);
    int v = cutResult->getEventVertex(eventsShown);
    eventsShown++;

    if (data != nullptr && data->getGraph() != nullptr && data->getGraph()->hasVertex(v))
    {
        string name = data->getGraph()->getVertex(v).label;
        if (kind == EVENT_DISCOVER)
        {
            lastMessage = "DISCOVER " + name + " (" + to_string(v) + "): disc = " + to_string(cutResult->getDisc(v)) + ".";
        }
        else
        {
            lastMessage = "FINISH " + name + " (" + to_string(v) + "): final low = " + to_string(cutResult->getLow(v)) + ".";
        }
    }

    // Move automatically to bridge selection once every event has been shown
    if (eventsShown >= totalEvents)
    {
        phase = PHASE_BRIDGES;
        lastMessage = "DFS numbering finished. Click every bridge street and press SUBMIT.";
    }
    return true;
}

void Level5_1::run()
{
    if (status != STATUS_PLAYING || phase != PHASE_NUMBER)
    {
        return;
    }

    // Replay all remaining numbering events (free, no star cap)
    while (phase == PHASE_NUMBER && status == STATUS_PLAYING)
    {
        if (!step())
        {
            break;
        }
    }
}

void Level5_1::toggleEdge(int e)
{
    if (status != STATUS_PLAYING || phase != PHASE_BRIDGES)
    {
        return;
    }
    if (selectedEdge == nullptr || e < 0 || e >= edgeCount)
    {
        return;
    }

    selectedEdge[e] = !selectedEdge[e];
    lastSubmitWrong = false;
}

void Level5_1::toggleVertex(int v)
{
    if (status != STATUS_PLAYING || phase != PHASE_CUTS)
    {
        return;
    }
    if (selectedVertex == nullptr || v < 0 || v >= vertexCount)
    {
        return;
    }

    selectedVertex[v] = !selectedVertex[v];
    lastSubmitWrong = false;
}

// check submitted bridges or cut vertices against Tarjan result
int Level5_1::submit()
{
    if (status != STATUS_PLAYING || cutResult == nullptr)
    {
        return ANSWER_WRONG;
    }

    int penalty = (data != nullptr && data->getMistakePenalty() > 0) ? data->getMistakePenalty() : 1;

    if (phase == PHASE_BRIDGES)
    {
        // Selected streets must equal the exact set of bridges
        bool allMatch = true;
        for (int e = 0; e < edgeCount; e++)
        {
            bool picked = (selectedEdge != nullptr) ? selectedEdge[e] : false;
            if (picked != cutResult->getIsBridge(e))
            {
                allMatch = false;
                break;
            }
        }

        if (allMatch)
        {
            lastSubmitWrong = false;
            phase = PHASE_CUTS;
            lastMessage = "All bridge streets confirmed! Now select every weak-point district and press SUBMIT.";
            return ANSWER_CORRECT;
        }

        lastSubmitWrong = true;
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(penalty);
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        lastMessage = "Incorrect bridge selection. Check the bridge rule: low[v] > disc[u].";
        return ANSWER_WRONG;
    }
    else if (phase == PHASE_CUTS)
    {
        // Selected districts must equal the exact set of cut vertices
        bool allMatch = true;
        for (int v = 0; v < vertexCount; v++)
        {
            bool picked = (selectedVertex != nullptr) ? selectedVertex[v] : false;
            if (picked != cutResult->getIsCutVertex(v))
            {
                allMatch = false;
                break;
            }
        }

        if (allMatch)
        {
            lastSubmitWrong = false;
            status = STATUS_WON;
            lastMessage = "All weak-point districts confirmed! Mission complete.";
            return ANSWER_CORRECT;
        }

        lastSubmitWrong = true;
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(penalty);
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        lastMessage = "Incorrect weak-point selection. Check the weak-point rule and the starting district.";
        return ANSWER_WRONG;
    }

    return ANSWER_WRONG;
}

int Level5_1::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateStars(status == STATUS_WON);
}

LevelData* Level5_1::getData() const
{
    return data;
}

int Level5_1::getPhase() const
{
    return phase;
}

int Level5_1::getStatus() const
{
    return status;
}

bool Level5_1::discShown(int v) const
{
    if (cutResult == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    for (int i = 0; i < eventsShown; i++)
    {
        if (cutResult->getEventKind(i) == EVENT_DISCOVER && cutResult->getEventVertex(i) == v)
        {
            return true;
        }
    }
    return false;
}

bool Level5_1::lowShown(int v) const
{
    if (cutResult == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    for (int i = 0; i < eventsShown; i++)
    {
        if (cutResult->getEventKind(i) == EVENT_FINISH && cutResult->getEventVertex(i) == v)
        {
            return true;
        }
    }
    return false;
}

int Level5_1::getDisc(int v) const
{
    if (cutResult == nullptr)
    {
        return -1;
    }
    return cutResult->getDisc(v);
}

int Level5_1::getLow(int v) const
{
    if (cutResult == nullptr)
    {
        return -1;
    }
    return cutResult->getLow(v);
}

bool Level5_1::isEdgeSelected(int e) const
{
    if (selectedEdge == nullptr || e < 0 || e >= edgeCount)
    {
        return false;
    }
    return selectedEdge[e];
}

bool Level5_1::isVertexSelected(int v) const
{
    if (selectedVertex == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    return selectedVertex[v];
}

bool Level5_1::isBridge(int e) const
{
    if (cutResult == nullptr)
    {
        return false;
    }
    return cutResult->getIsBridge(e);
}

bool Level5_1::isCutVertex(int v) const
{
    if (cutResult == nullptr)
    {
        return false;
    }
    return cutResult->getIsCutVertex(v);
}

int Level5_1::getEventsShown() const
{
    return eventsShown;
}

int Level5_1::getEventCount() const
{
    if (cutResult == nullptr)
    {
        return 0;
    }
    return cutResult->getEventCount();
}

int Level5_1::getLastEventKind() const
{
    if (cutResult == nullptr || eventsShown <= 0)
    {
        return -1;
    }
    return cutResult->getEventKind(eventsShown - 1);
}

int Level5_1::getLastEventVertex() const
{
    if (cutResult == nullptr || eventsShown <= 0)
    {
        return -1;
    }
    return cutResult->getEventVertex(eventsShown - 1);
}

bool Level5_1::wasLastWrong() const
{
    return lastSubmitWrong;
}

string Level5_1::getLastMessage() const
{
    return lastMessage;
}

int Level5_1::getHeat() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getHeat();
}

int Level5_1::getMaxHeat() const
{
    if (scoreManager == nullptr)
    {
        return (data != nullptr) ? data->getMaxHeat() : 4;
    }
    return scoreManager->getMaxHeat();
}

int Level5_1::getMistakes() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getMistakes();
}
