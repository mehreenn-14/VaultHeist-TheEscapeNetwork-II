#include "levels/Level1_2.h"
#include "core/GraphAlgorithms.h"
#include "engine/Validator.h"
using namespace std;

void Level1_2::initializeEmpty()
{
    data = nullptr;
    scoreManager = nullptr;
    phase = PHASE_BFS;
    status = STATUS_PLAYING;
    vertexCapacity = 0;

    visited = nullptr;
    parent = nullptr;
    queue = nullptr;
    front = 0;
    rear = 0;
    stack = nullptr;
    stackTop = -1;
    playerOrder = nullptr;
    playerOrderCount = 0;

    completedBfsOrder = nullptr;
    completedBfsOrderCount = 0;
    completedBfsParent = nullptr;
    bfsCompleted = false;

    completedDfsOrder = nullptr;
    completedDfsOrderCount = 0;
    completedDfsParent = nullptr;
    dfsCompleted = false;

    refComponentId = nullptr;
    componentFound = nullptr;
    componentFoundOrder = nullptr;
    totalComponents = 0;
    foundComponents = 0;
    playerSelection = nullptr;
    selectionCount = 0;

    cycleStage = 0;
    cycleAnswered = false;
    cycleAnswerYes = false;
    acceptedCycleEdge = -1;

    lastWrongVertex = -1;
    lastWrongEdge = -1;
}

void Level1_2::clearArrays()
{
    delete[] visited;
    visited = nullptr;

    delete[] parent;
    parent = nullptr;

    delete[] queue;
    queue = nullptr;
    front = 0;
    rear = 0;

    delete[] stack;
    stack = nullptr;
    stackTop = -1;

    delete[] playerOrder;
    playerOrder = nullptr;
    playerOrderCount = 0;

    delete[] completedBfsOrder;
    completedBfsOrder = nullptr;
    completedBfsOrderCount = 0;

    delete[] completedBfsParent;
    completedBfsParent = nullptr;
    bfsCompleted = false;

    delete[] completedDfsOrder;
    completedDfsOrder = nullptr;
    completedDfsOrderCount = 0;

    delete[] completedDfsParent;
    completedDfsParent = nullptr;
    dfsCompleted = false;

    delete[] refComponentId;
    refComponentId = nullptr;

    delete[] componentFound;
    componentFound = nullptr;

    delete[] componentFoundOrder;
    componentFoundOrder = nullptr;
    totalComponents = 0;
    foundComponents = 0;

    delete[] playerSelection;
    playerSelection = nullptr;
    selectionCount = 0;

    vertexCapacity = 0;
}

void Level1_2::copyFrom(const Level1_2& other)
{
    data = other.data; // borrowed pointer
    scoreManager = other.scoreManager; // borrowed pointer
    phase = other.phase;
    status = other.status;
    vertexCapacity = other.vertexCapacity;

    front = other.front;
    rear = other.rear;
    stackTop = other.stackTop;
    playerOrderCount = other.playerOrderCount;

    completedBfsOrderCount = other.completedBfsOrderCount;
    bfsCompleted = other.bfsCompleted;
    completedDfsOrderCount = other.completedDfsOrderCount;
    dfsCompleted = other.dfsCompleted;

    totalComponents = other.totalComponents;
    foundComponents = other.foundComponents;
    selectionCount = other.selectionCount;

    cycleStage = other.cycleStage;
    cycleAnswered = other.cycleAnswered;
    cycleAnswerYes = other.cycleAnswerYes;
    acceptedCycleEdge = other.acceptedCycleEdge;

    lastWrongVertex = other.lastWrongVertex;
    lastWrongEdge = other.lastWrongEdge;

    if (vertexCapacity > 0)
    {
        if (other.visited != nullptr)
        {
            visited = new bool[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) visited[i] = other.visited[i];
        }
        if (other.parent != nullptr)
        {
            parent = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) parent[i] = other.parent[i];
        }
        if (other.queue != nullptr)
        {
            queue = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) queue[i] = other.queue[i];
        }
        if (other.stack != nullptr)
        {
            stack = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) stack[i] = other.stack[i];
        }
        if (other.playerOrder != nullptr)
        {
            playerOrder = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) playerOrder[i] = other.playerOrder[i];
        }
        if (other.completedBfsOrder != nullptr)
        {
            completedBfsOrder = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) completedBfsOrder[i] = other.completedBfsOrder[i];
        }
        if (other.completedBfsParent != nullptr)
        {
            completedBfsParent = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) completedBfsParent[i] = other.completedBfsParent[i];
        }
        if (other.completedDfsOrder != nullptr)
        {
            completedDfsOrder = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) completedDfsOrder[i] = other.completedDfsOrder[i];
        }
        if (other.completedDfsParent != nullptr)
        {
            completedDfsParent = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) completedDfsParent[i] = other.completedDfsParent[i];
        }
        if (other.refComponentId != nullptr)
        {
            refComponentId = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) refComponentId[i] = other.refComponentId[i];
        }
        if (other.playerSelection != nullptr)
        {
            playerSelection = new int[vertexCapacity];
            for (int i = 0; i < vertexCapacity; i++) playerSelection[i] = other.playerSelection[i];
        }
    }

    if (totalComponents > 0)
    {
        if (other.componentFound != nullptr)
        {
            componentFound = new bool[totalComponents];
            for (int i = 0; i < totalComponents; i++) componentFound[i] = other.componentFound[i];
        }
        if (other.componentFoundOrder != nullptr)
        {
            componentFoundOrder = new int[totalComponents];
            for (int i = 0; i < totalComponents; i++) componentFoundOrder[i] = other.componentFoundOrder[i];
        }
    }
}

Level1_2& Level1_2::operator=(const Level1_2& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level1_2::~Level1_2()
{
    clearArrays();
}

void Level1_2::setLevelData(LevelData* newData)
{
    data = newData;
}

void Level1_2::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

void Level1_2::recordMistake()
{
    if (scoreManager != nullptr)
    {
        scoreManager->addMistake();
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
}

void Level1_2::saveCompletedBfs()
{
    if (vertexCapacity <= 0 || playerOrder == nullptr || parent == nullptr)
    {
        return;
    }
    delete[] completedBfsOrder;
    delete[] completedBfsParent;

    completedBfsOrder = new int[vertexCapacity];
    completedBfsParent = new int[vertexCapacity];
    completedBfsOrderCount = playerOrderCount;

    for (int i = 0; i < vertexCapacity; i++)
    {
        completedBfsOrder[i] = (i < playerOrderCount) ? playerOrder[i] : -1;
        completedBfsParent[i] = parent[i];
    }
    bfsCompleted = true;
}

void Level1_2::saveCompletedDfs()
{
    if (vertexCapacity <= 0 || playerOrder == nullptr || parent == nullptr)
    {
        return;
    }
    delete[] completedDfsOrder;
    delete[] completedDfsParent;

    completedDfsOrder = new int[vertexCapacity];
    completedDfsParent = new int[vertexCapacity];
    completedDfsOrderCount = playerOrderCount;

    for (int i = 0; i < vertexCapacity; i++)
    {
        completedDfsOrder[i] = (i < playerOrderCount) ? playerOrder[i] : -1;
        completedDfsParent[i] = parent[i];
    }
    dfsCompleted = true;
}

void Level1_2::beginBfsPhase()
{
    phase = PHASE_BFS;
    lastWrongVertex = -1;
    lastWrongEdge = -1;
    front = 0;
    rear = 0;
    playerOrderCount = 0;

    for (int i = 0; i < vertexCapacity; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    int startV = data->getStartVertex();
    if (data->getGraph()->hasVertex(startV))
    {
        visited[startV] = true;
        parent[startV] = -1;
        queue[rear] = startV;
        rear++;
        playerOrder[playerOrderCount] = startV;
        playerOrderCount++;
    }

    // If start vertex has no neighbours, BFS finishes immediately and moves to DFS
    if (getExpectedNext() == -1)
    {
        saveCompletedBfs();
        beginDfsPhase();
    }
}

void Level1_2::beginDfsPhase()
{
    phase = PHASE_DFS;
    lastWrongVertex = -1;
    lastWrongEdge = -1;
    stackTop = -1;
    playerOrderCount = 0;

    for (int i = 0; i < vertexCapacity; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    int startV = data->getStartVertex();
    if (data->getGraph()->hasVertex(startV))
    {
        visited[startV] = true;
        parent[startV] = -1;
        stackTop = 0;
        stack[stackTop] = startV;
        playerOrder[playerOrderCount] = startV;
        playerOrderCount++;
    }

    // If start vertex has no neighbours, DFS finishes immediately and moves to COMPONENTS
    if (getExpectedNext() == -1)
    {
        saveCompletedDfs();
        beginComponentsPhase();
    }
}

void Level1_2::beginComponentsPhase()
{
    phase = PHASE_COMPONENTS;
    selectionCount = 0;
    lastWrongVertex = -1;
    lastWrongEdge = -1;
}

void Level1_2::start()
{
    clearArrays();

    phase = PHASE_BFS;
    status = STATUS_PLAYING;
    cycleStage = 0;
    cycleAnswered = false;
    cycleAnswerYes = false;
    acceptedCycleEdge = -1;
    lastWrongVertex = -1;
    lastWrongEdge = -1;

    int levelMaxHeat = (data != nullptr) ? data->getMaxHeat() : 4;
    if (scoreManager != nullptr)
    {
        scoreManager->startAttempt(levelMaxHeat);
    }

    if (data == nullptr || data->getGraph() == nullptr || data->getGraph()->getVertexCount() <= 0)
    {
        return;
    }

    Graph* graph = data->getGraph();
    vertexCapacity = graph->getVertexCount();

    visited = new bool[vertexCapacity];
    parent = new int[vertexCapacity];
    queue = new int[vertexCapacity];
    stack = new int[vertexCapacity];
    playerOrder = new int[vertexCapacity];
    playerSelection = new int[vertexCapacity];

    for (int i = 0; i < vertexCapacity; i++)
    {
        visited[i] = false;
        parent[i] = -1;
        queue[i] = -1;
        stack[i] = -1;
        playerOrder[i] = -1;
        playerSelection[i] = -1;
    }

    GraphAlgorithms algos;
    totalComponents = algos.findConnectedComponents(graph, refComponentId);
    foundComponents = 0;
    if (totalComponents > 0)
    {
        componentFound = new bool[totalComponents];
        componentFoundOrder = new int[totalComponents];
        for (int i = 0; i < totalComponents; i++)
        {
            componentFound[i] = false;
            componentFoundOrder[i] = -1;
        }
    }

    beginBfsPhase();
}

int Level1_2::getExpectedNext()
{
    if (status != STATUS_PLAYING || data == nullptr || data->getGraph() == nullptr || visited == nullptr)
    {
        return -1;
    }

    Graph* graph = data->getGraph();

    if (phase == PHASE_BFS)
    {
        while (front < rear)
        {
            int current = queue[front];
            int deg = graph->getNeighbourCount(current);
            for (int i = 0; i < deg; i++)
            {
                int neighbor = graph->getNeighbour(current, i);
                if (!visited[neighbor])
                {
                    return neighbor;
                }
            }
            // No undiscovered neighbours remain for this front vertex: dequeue automatically
            front++;
        }
        return -1;
    }

    if (phase == PHASE_DFS)
    {
        while (stackTop >= 0)
        {
            int current = stack[stackTop];
            int deg = graph->getNeighbourCount(current);
            for (int i = 0; i < deg; i++)
            {
                int adjVertex = graph->getNeighbour(current, i);
                if (!visited[adjVertex])
                {
                    return adjVertex;
                }
            }
            // No unvisited neighbours remain for top vertex: backtrack (pop) automatically
            stackTop--;
        }
        return -1;
    }

    return -1;
}

// check next BFS/DFS click against queue/stack and advance phase when done
int Level1_2::pickVertex(int v)
{
    if (status != STATUS_PLAYING || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }

    Graph* graph = data->getGraph();
    if (!graph->hasVertex(v))
    {
        return ANSWER_WRONG;
    }

    if (phase == PHASE_BFS || phase == PHASE_DFS)
    {
        int expected = getExpectedNext();
        if (expected >= 0 && v == expected)
        {
            int currentParent = (phase == PHASE_BFS) ? queue[front] : stack[stackTop];
            visited[v] = true;
            parent[v] = currentParent;
            playerOrder[playerOrderCount] = v;
            playerOrderCount++;

            if (phase == PHASE_BFS)
            {
                queue[rear] = v;
                rear++;
            }
            else
            {
                stackTop++;
                stack[stackTop] = v;
            }

            lastWrongVertex = -1;

            // Advance queue front / stack top and transition phase if traversal completed
            if (getExpectedNext() == -1)
            {
                if (phase == PHASE_BFS)
                {
                    saveCompletedBfs();
                    beginDfsPhase();
                }
                else
                {
                    saveCompletedDfs();
                    beginComponentsPhase();
                }
            }
            return ANSWER_CORRECT;
        }

        lastWrongVertex = v;
        recordMistake();
        return ANSWER_WRONG;
    }

    if (phase == PHASE_COMPONENTS)
    {
        // Ignore clicks on vertices belonging to an already-found component
        if (refComponentId != nullptr && componentFound != nullptr)
        {
            int cid = refComponentId[v];
            if (cid >= 0 && cid < totalComponents && componentFound[cid])
            {
                return ANSWER_CORRECT;
            }
        }

        if (playerSelection == nullptr)
        {
            return ANSWER_WRONG;
        }

        lastWrongVertex = -1;

        // Toggle off if already selected
        for (int i = 0; i < selectionCount; i++)
        {
            if (playerSelection[i] == v)
            {
                for (int j = i; j < selectionCount - 1; j++)
                {
                    playerSelection[j] = playerSelection[j + 1];
                }
                selectionCount--;
                return ANSWER_CORRECT;
            }
        }

        // Toggle on
        if (selectionCount < vertexCapacity)
        {
            playerSelection[selectionCount] = v;
            selectionCount++;
        }
        return ANSWER_CORRECT;
    }

    return ANSWER_WRONG;
}

// check if selected vertices match one unfound connected component
int Level1_2::submitComponent()
{
    if (status != STATUS_PLAYING || phase != PHASE_COMPONENTS || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }
    if (playerSelection == nullptr || refComponentId == nullptr || componentFound == nullptr || selectionCount <= 0)
    {
        recordMistake();
        return ANSWER_WRONG;
    }

    int targetComp = refComponentId[playerSelection[0]];
    bool valid = (targetComp >= 0 && targetComp < totalComponents && !componentFound[targetComp]);

    if (valid)
    {
        for (int i = 0; i < selectionCount; i++)
        {
            if (refComponentId[playerSelection[i]] != targetComp)
            {
                valid = false;
                break;
            }
        }
    }

    if (valid)
    {
        int expectedSize = 0;
        for (int v = 0; v < vertexCapacity; v++)
        {
            if (refComponentId[v] == targetComp)
            {
                expectedSize++;
            }
        }
        if (selectionCount != expectedSize)
        {
            valid = false;
        }
    }

    if (valid)
    {
        componentFound[targetComp] = true;
        componentFoundOrder[targetComp] = foundComponents;
        foundComponents++;
        selectionCount = 0;
        lastWrongVertex = -1;

        if (foundComponents >= totalComponents)
        {
            phase = PHASE_CYCLE;
            cycleStage = 0;
        }
        return ANSWER_CORRECT;
    }

    recordMistake();
    return ANSWER_WRONG;
}

// check YES/NO cycle answer and move to picking a cycle edge if needed
int Level1_2::answerCycleQuestion(bool playerSaysYes)
{
    if (status != STATUS_PLAYING || phase != PHASE_CYCLE || cycleStage != 0 || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }

    GraphAlgorithms algos;
    bool actualHasCycle = algos.hasCycle(data->getGraph());

    if (playerSaysYes == actualHasCycle)
    {
        cycleAnswered = true;
        cycleAnswerYes = playerSaysYes;
        lastWrongEdge = -1;
        if (actualHasCycle)
        {
            cycleStage = 1;
        }
        else
        {
            status = STATUS_WON;
        }
        return ANSWER_CORRECT;
    }

    recordMistake();
    return ANSWER_WRONG;
}

int Level1_2::pickEdge(int edgeIndex)
{
    if (status != STATUS_PLAYING || phase != PHASE_CYCLE || cycleStage != 1 || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }

    Graph* graph = data->getGraph();
    if (edgeIndex < 0 || edgeIndex >= graph->getEdgeCount())
    {
        return ANSWER_WRONG;
    }

    Validator validator;
    if (validator.isEdgeOnCycle(graph, edgeIndex))
    {
        acceptedCycleEdge = edgeIndex;
        lastWrongEdge = -1;
        status = STATUS_WON;
        return ANSWER_CORRECT;
    }

    lastWrongEdge = edgeIndex;
    recordMistake();
    return ANSWER_WRONG;
}

bool Level1_2::step()
{
    if (status != STATUS_PLAYING || (phase != PHASE_BFS && phase != PHASE_DFS))
    {
        return false;
    }

    int nextV = getExpectedNext();
    if (nextV < 0)
    {
        return false;
    }

    pickVertex(nextV);
    return true;
}

void Level1_2::run()
{
    if (status != STATUS_PLAYING || (phase != PHASE_BFS && phase != PHASE_DFS))
    {
        return;
    }

    if (scoreManager != nullptr)
    {
        scoreManager->markHelpUsed();
    }

    int startPhase = phase;
    while (status == STATUS_PLAYING && phase == startPhase)
    {
        if (!step())
        {
            break;
        }
    }
}

void Level1_2::clearLastWrong()
{
    lastWrongVertex = -1;
    lastWrongEdge = -1;
}

LevelData* Level1_2::getData() const
{
    return data;
}

int Level1_2::getPhase() const
{
    return phase;
}

int Level1_2::getStatus() const
{
    return status;
}

int Level1_2::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateStars(status == STATUS_WON);
}

int Level1_2::getHeat() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getHeat();
}

int Level1_2::getMaxHeat() const
{
    if (scoreManager == nullptr)
    {
        return (data != nullptr) ? data->getMaxHeat() : 4;
    }
    return scoreManager->getMaxHeat();
}

int Level1_2::getMistakes() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getMistakes();
}

bool Level1_2::wasHelpUsed() const
{
    if (scoreManager == nullptr)
    {
        return false;
    }
    return scoreManager->wasHelpUsed();
}

int Level1_2::getStartVertex() const
{
    if (data == nullptr)
    {
        return 0;
    }
    return data->getStartVertex();
}

int Level1_2::getCurrentVertex() const
{
    if (phase == PHASE_BFS && queue != nullptr && front < rear)
    {
        return queue[front];
    }
    if (phase == PHASE_DFS && stack != nullptr && stackTop >= 0)
    {
        return stack[stackTop];
    }
    return -1;
}

int Level1_2::getQueueCount() const
{
    if (queue == nullptr || rear <= front)
    {
        return 0;
    }
    return rear - front;
}

int Level1_2::getQueueItem(int index) const
{
    int count = getQueueCount();
    if (index < 0 || index >= count || queue == nullptr)
    {
        return -1;
    }
    return queue[front + index];
}

int Level1_2::getStackCount() const
{
    if (stack == nullptr || stackTop < 0)
    {
        return 0;
    }
    return stackTop + 1;
}

int Level1_2::getStackItem(int index) const
{
    int count = getStackCount();
    if (index < 0 || index >= count || stack == nullptr)
    {
        return -1;
    }
    return stack[index];
}

bool Level1_2::isVisited(int v) const
{
    if (visited == nullptr || v < 0 || v >= vertexCapacity)
    {
        return false;
    }
    return visited[v];
}

bool Level1_2::isInFrontier(int v) const
{
    if (phase == PHASE_BFS && queue != nullptr)
    {
        for (int i = front; i < rear; i++)
        {
            if (queue[i] == v)
            {
                return true;
            }
        }
    }
    else if (phase == PHASE_DFS && stack != nullptr)
    {
        for (int i = 0; i <= stackTop; i++)
        {
            if (stack[i] == v)
            {
                return true;
            }
        }
    }
    return false;
}

int Level1_2::getPlayerOrderCount() const
{
    return playerOrderCount;
}

int Level1_2::getPlayerOrderItem(int index) const
{
    if (playerOrder == nullptr || index < 0 || index >= playerOrderCount)
    {
        return -1;
    }
    return playerOrder[index];
}

bool Level1_2::isBfsCompleted() const
{
    return bfsCompleted;
}

const int* Level1_2::getCompletedBfsOrder() const
{
    return completedBfsOrder;
}

int Level1_2::getCompletedBfsOrderCount() const
{
    return completedBfsOrderCount;
}

const int* Level1_2::getCompletedBfsParent() const
{
    return completedBfsParent;
}

bool Level1_2::isDfsCompleted() const
{
    return dfsCompleted;
}

const int* Level1_2::getCompletedDfsOrder() const
{
    return completedDfsOrder;
}

int Level1_2::getCompletedDfsOrderCount() const
{
    return completedDfsOrderCount;
}

const int* Level1_2::getCompletedDfsParent() const
{
    return completedDfsParent;
}

int Level1_2::getTotalComponentCount() const
{
    return totalComponents;
}

int Level1_2::getFoundComponentCount() const
{
    return foundComponents;
}

bool Level1_2::isComponentFound(int compId) const
{
    if (componentFound == nullptr || compId < 0 || compId >= totalComponents)
    {
        return false;
    }
    return componentFound[compId];
}

int Level1_2::getVertexComponentId(int v) const
{
    if (refComponentId == nullptr || v < 0 || v >= vertexCapacity)
    {
        return -1;
    }
    return refComponentId[v];
}

char Level1_2::getVertexFoundLetter(int v) const
{
    if (refComponentId == nullptr || componentFound == nullptr || componentFoundOrder == nullptr)
    {
        return '\0';
    }
    if (v < 0 || v >= vertexCapacity)
    {
        return '\0';
    }
    int cid = refComponentId[v];
    if (cid < 0 || cid >= totalComponents || !componentFound[cid])
    {
        return '\0';
    }
    return (char)('A' + componentFoundOrder[cid]);
}

int Level1_2::getSelectionCount() const
{
    return selectionCount;
}

int Level1_2::getSelectedVertex(int index) const
{
    if (playerSelection == nullptr || index < 0 || index >= selectionCount)
    {
        return -1;
    }
    return playerSelection[index];
}

bool Level1_2::isVertexSelected(int v) const
{
    if (playerSelection == nullptr)
    {
        return false;
    }
    for (int i = 0; i < selectionCount; i++)
    {
        if (playerSelection[i] == v)
        {
            return true;
        }
    }
    return false;
}

int Level1_2::getCycleStage() const
{
    return cycleStage;
}

bool Level1_2::isCycleAnswered() const
{
    return cycleAnswered;
}

bool Level1_2::getCycleAnswerYes() const
{
    return cycleAnswerYes;
}

int Level1_2::getAcceptedCycleEdge() const
{
    return acceptedCycleEdge;
}

int Level1_2::getLastWrongVertex() const
{
    return lastWrongVertex;
}

int Level1_2::getLastWrongEdge() const
{
    return lastWrongEdge;
}
