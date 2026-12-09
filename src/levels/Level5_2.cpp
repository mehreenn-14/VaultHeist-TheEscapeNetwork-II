#include "levels/Level5_2.h"
#include "engine/Validator.h"
using namespace std;

void Level5_2::initializeEmpty()
{
    data = nullptr;
    scoreManager = nullptr;
    stage = STAGE_PATH;
    status = STATUS_PLAYING;
    vertexCount = 0;
    source = 0;
    sink = -1;
    capacity = nullptr;
    residual = nullptr;
    flowValue = 0;
    playerPath = nullptr;
    pathLength = 0;
    side = nullptr;
    augLogs = nullptr;
    augCount = 0;
    augCapacity = 0;
    lastMessage = "";
}

void Level5_2::clearArrays()
{
    if (capacity != nullptr)
    {
        for (int i = 0; i < vertexCount; i++)
        {
            delete[] capacity[i];
            capacity[i] = nullptr;
        }
        delete[] capacity;
        capacity = nullptr;
    }

    if (residual != nullptr)
    {
        for (int i = 0; i < vertexCount; i++)
        {
            delete[] residual[i];
            residual[i] = nullptr;
        }
        delete[] residual;
        residual = nullptr;
    }

    delete[] playerPath;
    playerPath = nullptr;
    pathLength = 0;

    delete[] side;
    side = nullptr;

    delete[] augLogs;
    augLogs = nullptr;
    augCount = 0;
    augCapacity = 0;

    vertexCount = 0;
}

void Level5_2::copyFrom(const Level5_2& other)
{
    data = other.data;
    scoreManager = other.scoreManager;
    stage = other.stage;
    status = other.status;
    vertexCount = other.vertexCount;
    source = other.source;
    sink = other.sink;
    flowValue = other.flowValue;
    pathLength = other.pathLength;
    lastMessage = other.lastMessage;

    if (vertexCount > 0)
    {
        capacity = new int*[vertexCount];
        residual = new int*[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            capacity[i] = new int[vertexCount];
            residual[i] = new int[vertexCount];
            for (int j = 0; j < vertexCount; j++)
            {
                capacity[i][j] = (other.capacity != nullptr) ? other.capacity[i][j] : 0;
                residual[i][j] = (other.residual != nullptr) ? other.residual[i][j] : 0;
            }
        }

        playerPath = new int[vertexCount];
        side = new bool[vertexCount];
        for (int i = 0; i < vertexCount; i++)
        {
            playerPath[i] = (other.playerPath != nullptr) ? other.playerPath[i] : -1;
            side[i] = (other.side != nullptr) ? other.side[i] : false;
        }
    }

    if (other.augCount > 0 && other.augLogs != nullptr)
    {
        augCapacity = (other.augCapacity > other.augCount) ? other.augCapacity : other.augCount;
        augCount = other.augCount;
        augLogs = new string[augCapacity];
        for (int i = 0; i < augCount; i++)
        {
            augLogs[i] = other.augLogs[i];
        }
    }
}

Level5_2& Level5_2::operator=(const Level5_2& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level5_2::~Level5_2()
{
    clearArrays();
}

void Level5_2::setLevelData(LevelData* newData)
{
    data = newData;
}

void Level5_2::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

void Level5_2::appendAugLog(string entry)
{
    if (augCount >= augCapacity)
    {
        int newCap = (augCapacity > 0) ? augCapacity * 2 : 8;
        string* grown = new string[newCap];
        for (int i = 0; i < augCount; i++)
        {
            grown[i] = augLogs[i];
        }
        delete[] augLogs;
        augLogs = grown;
        augCapacity = newCap;
    }
    augLogs[augCount] = entry;
    augCount++;
}

// BFS over current residual matrix (same queue shape as task1.cpp).
// BFS on residual graph for shortest augmenting path
int Level5_2::findShortestPath(int* outPath, int& outLen) const
{
    outLen = 0;
    if (residual == nullptr || vertexCount <= 0 || source < 0 || sink < 0)
    {
        return -1;
    }

    bool* visited = new bool[vertexCount];
    int* parent = new int[vertexCount];
    int* queue = new int[vertexCount];
    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    int front = 0;
    int rear = 0;
    queue[rear] = source;
    rear++;
    visited[source] = true;

    while (front < rear)
    {
        int current = queue[front];
        front++;

        for (int v = 0; v < vertexCount; v++)
        {
            if (!visited[v] && residual[current][v] > 0)
            {
                visited[v] = true;
                parent[v] = current;
                queue[rear] = v;
                rear++;
            }
        }
    }

    int streets = -1;
    if (visited[sink])
    {
        int* rev = new int[vertexCount];
        int revLen = 0;
        for (int v = sink; v != -1 && revLen < vertexCount; v = parent[v])
        {
            rev[revLen] = v;
            revLen++;
        }
        streets = revLen - 1;
        if (outPath != nullptr)
        {
            for (int i = 0; i < revLen; i++)
            {
                outPath[i] = rev[revLen - 1 - i];
            }
            outLen = revLen;
        }
        delete[] rev;
    }

    delete[] visited;
    delete[] parent;
    delete[] queue;
    return streets;
}

// push bottleneck flow along path and update residual graph
void Level5_2::applyAugment(const int* path, int len)
{
    if (path == nullptr || len < 2 || residual == nullptr)
    {
        return;
    }

    // Find the smallest residual capacity along this augmenting path
    int bottleneck = INF;
    for (int i = 0; i < len - 1; i++)
    {
        int u = path[i];
        int v = path[i + 1];
        bottleneck = minOf(bottleneck, residual[u][v]);
    }

    // Push flow and update both forward and reverse residual entries
    for (int i = 0; i < len - 1; i++)
    {
        int u = path[i];
        int v = path[i + 1];
        residual[u][v] = residual[u][v] - bottleneck;
        residual[v][u] = residual[v][u] + bottleneck;
    }

    flowValue = flowValue + bottleneck;

    // Record readable augmentation history line
    string pathStr = "";
    Graph* graph = (data != nullptr) ? data->getGraph() : nullptr;
    for (int i = 0; i < len; i++)
    {
        if (i > 0)
        {
            pathStr += " -> ";
        }
        if (graph != nullptr && graph->hasVertex(path[i]))
        {
            pathStr += graph->getVertex(path[i]).label;
        }
        else
        {
            pathStr += to_string(path[i]);
        }
    }
    string logEntry = pathStr + "  (+" + to_string(bottleneck) + ")";
    appendAugLog(logEntry);

    pathLength = 0;

    // Check if another augmenting path exists in the updated residual graph
    int dummyLen = 0;
    int nextShortest = findShortestPath(nullptr, dummyLen);
    if (nextShortest < 0)
    {
        stage = STAGE_CUT;
        lastMessage = "No more augmenting paths. Maximum flow = " + to_string(flowValue) + ".";
    }
    else
    {
        lastMessage = "Pushed " + to_string(bottleneck) + " units along " + pathStr +
            ". Total flow = " + to_string(flowValue) + ".";
    }
}

void Level5_2::start()
{
    clearArrays();
    stage = STAGE_PATH;
    status = STATUS_PLAYING;
    flowValue = 0;
    lastMessage = "Click Vault District to start a shortest augmenting path to Airfield.";

    if (data == nullptr || data->getGraph() == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    vertexCount = graph->getVertexCount();
    source = data->getSource();
    sink = data->getSink();

    capacity = new int*[vertexCount];
    residual = new int*[vertexCount];
    for (int i = 0; i < vertexCount; i++)
    {
        capacity[i] = new int[vertexCount];
        residual[i] = new int[vertexCount];
        for (int j = 0; j < vertexCount; j++)
        {
            capacity[i][j] = 0;
            residual[i][j] = 0;
        }
    }

    int E = graph->getEdgeCount();
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (graph->hasVertex(e.from) && graph->hasVertex(e.to) && e.capacity > 0)
        {
            capacity[e.from][e.to] = capacity[e.from][e.to] + e.capacity;
            residual[e.from][e.to] = residual[e.from][e.to] + e.capacity;
        }
    }

    playerPath = new int[vertexCount];
    pathLength = 0;

    side = new bool[vertexCount];
    for (int i = 0; i < vertexCount; i++)
    {
        side[i] = (i == source);
    }

    if (scoreManager != nullptr)
    {
        int mh = data->getMaxHeat();
        if (mh <= 0)
        {
            mh = 5;
        }
        scoreManager->startAttempt(mh);
    }
}

int Level5_2::clickDistrict(int v)
{
    if (status != STATUS_PLAYING || stage != STAGE_PATH || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }
    if (v < 0 || v >= vertexCount || playerPath == nullptr || residual == nullptr)
    {
        return ANSWER_WRONG;
    }

    Graph* graph = data->getGraph();
    int penalty = (data->getMistakePenalty() > 0) ? data->getMistakePenalty() : 1;

    // First click must be the source district
    if (pathLength == 0)
    {
        if (v == source)
        {
            playerPath[0] = v;
            pathLength = 1;
            lastMessage = "Path started at " + graph->getVertex(v).label + ". Click the next district with capacity left.";
            return ANSWER_CORRECT;
        }

        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(penalty);
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        lastMessage = "Path must start at " + graph->getVertex(source).label + ".";
        return ANSWER_WRONG;
    }

    // Do not allow revisiting a district already on the path
    bool alreadyOnPath = false;
    for (int i = 0; i < pathLength; i++)
    {
        if (playerPath[i] == v)
        {
            alreadyOnPath = true;
            break;
        }
    }

    int last = playerPath[pathLength - 1];
    if (!alreadyOnPath && residual[last][v] > 0)
    {
        playerPath[pathLength] = v;
        pathLength++;
        if (v == sink)
        {
            lastMessage = "Reached " + graph->getVertex(sink).label + ". Press PUSH FLOW to augment.";
        }
        else
        {
            lastMessage = "Added " + graph->getVertex(v).label + " (residual " + to_string(residual[last][v]) + ").";
        }
        return ANSWER_CORRECT;
    }

    // Invalid step: record mistake with plain-language message
    if (scoreManager != nullptr)
    {
        scoreManager->addMistake(penalty);
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
    lastMessage = "No capacity left from " + graph->getVertex(last).label + " to " + graph->getVertex(v).label;
    return ANSWER_WRONG;
}

// check if player path is a shortest augmenting path and push its flow
int Level5_2::pushFlow()
{
    if (status != STATUS_PLAYING || stage != STAGE_PATH || playerPath == nullptr)
    {
        return ANSWER_WRONG;
    }
    if (pathLength < 2 || playerPath[pathLength - 1] != sink)
    {
        lastMessage = "Finish your path at Airfield before pressing PUSH FLOW.";
        return ANSWER_WRONG;
    }

    int dummyLen = 0;
    int shortest = findShortestPath(nullptr, dummyLen);
    int playerStreets = pathLength - 1;
    int penalty = (data != nullptr && data->getMistakePenalty() > 0) ? data->getMistakePenalty() : 1;

    // Edmonds-Karp requires a shortest augmenting path (fewest streets)
    if (shortest < 0 || playerStreets > shortest)
    {
        if (scoreManager != nullptr)
        {
            scoreManager->addMistake(penalty);
            if (scoreManager->isBudgetExhausted())
            {
                status = STATUS_LOST;
            }
        }
        pathLength = 0;
        lastMessage = "Edmonds-Karp always uses a path with the fewest streets";
        return ANSWER_WRONG;
    }

    applyAugment(playerPath, pathLength);
    return ANSWER_CORRECT;
}

void Level5_2::clearPath()
{
    if (status != STATUS_PLAYING || stage != STAGE_PATH)
    {
        return;
    }
    pathLength = 0;
    lastMessage = "Path cleared. Click Vault District to build a new shortest path.";
}

void Level5_2::toggleSide(int v)
{
    if (status != STATUS_PLAYING || stage != STAGE_CUT || side == nullptr)
    {
        return;
    }
    if (v < 0 || v >= vertexCount || v == source || v == sink)
    {
        return;
    }
    side[v] = !side[v];
}

// check if selected S-side cut capacity equals max flow
int Level5_2::submitCut()
{
    if (status != STATUS_PLAYING || stage != STAGE_CUT || data == nullptr || data->getGraph() == nullptr || side == nullptr)
    {
        return ANSWER_WRONG;
    }

    Validator validator;
    int c = validator.cutValue(data->getGraph(), side);
    if (c == flowValue)
    {
        status = STATUS_WON;
        lastMessage = "Minimum cut confirmed! Cut capacity = " + to_string(c) + " = maximum flow.";
        return ANSWER_CORRECT;
    }

    int penalty = (data->getMistakePenalty() > 0) ? data->getMistakePenalty() : 1;
    if (scoreManager != nullptr)
    {
        scoreManager->addMistake(penalty);
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
    lastMessage = "Your cut has capacity " + to_string(c) + ", but the maximum flow is " + to_string(flowValue);
    return ANSWER_WRONG;
}

bool Level5_2::step()
{
    if (status != STATUS_PLAYING || stage != STAGE_PATH || vertexCount <= 0)
    {
        return false;
    }

    int* shortestPath = new int[vertexCount];
    int len = 0;
    int streets = findShortestPath(shortestPath, len);
    if (streets < 0 || len < 2)
    {
        delete[] shortestPath;
        stage = STAGE_CUT;
        lastMessage = "No more augmenting paths. Maximum flow = " + to_string(flowValue) + ".";
        return false;
    }

    applyAugment(shortestPath, len);
    delete[] shortestPath;
    return true;
}

void Level5_2::run()
{
    if (status != STATUS_PLAYING || stage != STAGE_PATH)
    {
        return;
    }

    while (stage == STAGE_PATH && status == STATUS_PLAYING)
    {
        if (!step())
        {
            break;
        }
    }

    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }
}

int Level5_2::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateStars(status == STATUS_WON);
}

LevelData* Level5_2::getData() const
{
    return data;
}

int Level5_2::getStage() const
{
    return stage;
}

int Level5_2::getStatus() const
{
    return status;
}

int Level5_2::getSource() const
{
    return source;
}

int Level5_2::getSink() const
{
    return sink;
}

int Level5_2::getVertexCount() const
{
    return vertexCount;
}

int Level5_2::getFlowValue() const
{
    return flowValue;
}

int Level5_2::getCapacity(int u, int v) const
{
    if (capacity == nullptr || u < 0 || u >= vertexCount || v < 0 || v >= vertexCount)
    {
        return 0;
    }
    return capacity[u][v];
}

int Level5_2::getResidual(int u, int v) const
{
    if (residual == nullptr || u < 0 || u >= vertexCount || v < 0 || v >= vertexCount)
    {
        return 0;
    }
    return residual[u][v];
}

int Level5_2::getFlowOn(int u, int v) const
{
    if (capacity == nullptr || residual == nullptr || u < 0 || u >= vertexCount || v < 0 || v >= vertexCount)
    {
        return 0;
    }
    if (capacity[u][v] <= 0)
    {
        return 0;
    }
    int used = capacity[u][v] - residual[u][v];
    return (used > 0) ? used : 0;
}

int Level5_2::getPathLength() const
{
    return pathLength;
}

int Level5_2::getPathVertex(int i) const
{
    if (playerPath == nullptr || i < 0 || i >= pathLength)
    {
        return -1;
    }
    return playerPath[i];
}

bool Level5_2::isInSide(int v) const
{
    if (side == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    return side[v];
}

int Level5_2::getCurrentCutValue() const
{
    if (data == nullptr || data->getGraph() == nullptr || side == nullptr)
    {
        return 0;
    }
    Validator validator;
    return validator.cutValue(data->getGraph(), side);
}

int Level5_2::getAugCount() const
{
    return augCount;
}

string Level5_2::getAugLog(int i) const
{
    if (augLogs == nullptr || i < 0 || i >= augCount)
    {
        return "";
    }
    return augLogs[i];
}

string Level5_2::getLastMessage() const
{
    return lastMessage;
}

void Level5_2::fillFlowResult(FlowResult& outResult) const
{
    if (vertexCount <= 0)
    {
        return;
    }
    outResult.allocate(vertexCount);
    outResult.maxFlow = flowValue;
    for (int i = 0; i < vertexCount; i++)
    {
        outResult.cutSet[i] = isInSide(i);
        for (int j = 0; j < vertexCount; j++)
        {
            outResult.flow[i][j] = getFlowOn(i, j);
        }
    }
}

int Level5_2::getHeat() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getHeat();
}

int Level5_2::getMaxHeat() const
{
    if (scoreManager == nullptr)
    {
        return (data != nullptr) ? data->getMaxHeat() : 5;
    }
    return scoreManager->getMaxHeat();
}

int Level5_2::getMistakes() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getMistakes();
}

bool Level5_2::wasHelpUsed() const
{
    if (scoreManager == nullptr)
    {
        return false;
    }
    return scoreManager->wasHelpUsed();
}
