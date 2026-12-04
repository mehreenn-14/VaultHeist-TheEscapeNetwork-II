#include "Validator.h"
#include "GraphAlgorithms.h"
#include <iostream>
using namespace std;

bool Validator::containsValue(const int* arr, int count, int value) const
{
    if (arr == nullptr)
    {
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        if (arr[i] == value)
        {
            return true;
        }
    }
    return false;
}

bool Validator::hasDuplicates(const int* arr, int count) const
{
    if (arr == nullptr)
    {
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (arr[i] == arr[j])
            {
                return true;
            }
        }
    }
    return false;
}

bool Validator::setsEqual(const int* setA, int countA, const int* setB, int countB) const
{
    if (countA != countB)
    {
        return false;
    }
    if (countA == 0)
    {
        return true;
    }
    if (setA == nullptr || setB == nullptr)
    {
        return false;
    }
    if (hasDuplicates(setA, countA) || hasDuplicates(setB, countB))
    {
        return false;
    }
    for (int i = 0; i < countA; i++)
    {
        if (!containsValue(setB, countB, setA[i]))
        {
            return false;
        }
    }
    return true;
}

bool Validator::arraysEqual(const int* arrA, int countA, const int* arrB, int countB) const
{
    if (countA != countB)
    {
        return false;
    }
    if (countA == 0)
    {
        return true;
    }
    if (arrA == nullptr || arrB == nullptr)
    {
        return false;
    }
    for (int i = 0; i < countA; i++)
    {
        if (arrA[i] != arrB[i])
        {
            return false;
        }
    }
    return true;
}

void Validator::markReachableSkippingEdge(Graph* graph, int start, int skipU, int skipV, bool* reachable) const
{
    if (graph == nullptr || reachable == nullptr || !graph->hasVertex(start))
    {
        return;
    }

    int V = graph->getVertexCount();
    int* q = new int[V];
    int front = 0;
    int rear = 0;

    reachable[start] = true;
    q[rear] = start;
    rear++;

    while (front < rear)
    {
        int curr = q[front];
        front++;

        int deg = graph->getNeighbourCount(curr);
        for (int i = 0; i < deg; i++)
        {
            int nb = graph->getNeighbour(curr, i);
            if ((curr == skipU && nb == skipV) || (curr == skipV && nb == skipU))
            {
                continue;
            }
            if (graph->hasVertex(nb) && !reachable[nb])
            {
                reachable[nb] = true;
                q[rear] = nb;
                rear++;
            }
        }
    }

    delete[] q;
}

int Validator::matrixEntryFromAdjList(Graph* graph, int row, int col) const
{
    if (graph == nullptr || !graph->hasVertex(row) || !graph->hasVertex(col))
    {
        return 0;
    }
    int deg = graph->getNeighbourCount(row);
    for (int i = 0; i < deg; i++)
    {
        if (graph->getNeighbour(row, i) == col)
        {
            return 1;
        }
    }
    return 0;
}

string Validator::formatDistrictList(Graph* graph, const int* ids, int count) const
{
    if (graph == nullptr || ids == nullptr || count <= 0)
    {
        return "";
    }

    string result = "";
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            if (i == count - 1)
            {
                result += " and ";
            }
            else
            {
                result += ", ";
            }
        }
        result += graph->getVertex(ids[i]).label;
    }
    return result;
}

bool Validator::representationsAgree(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    for (int a = 0; a < V; a++)
    {
        for (int b = 0; b < V; b++)
        {
            int cell = graph->getMatrixCell(a, b);
            if (cell != 0 && cell != 1)
            {
                return false;
            }
            bool inMatrix = (cell == 1);

            // Check adjacency list of a
            bool inAdjList = false;
            int deg = graph->getNeighbourCount(a);
            for (int k = 0; k < deg; k++)
            {
                if (graph->getNeighbour(a, k) == b)
                {
                    inAdjList = true;
                    break;
                }
            }

            // Check edge list
            bool inEdgeList = false;
            for (int e = 0; e < E; e++)
            {
                Edge edge = graph->getEdge(e);
                if (edge.from == a && edge.to == b)
                {
                    inEdgeList = true;
                    break;
                }
                if (!edge.directed && edge.from == b && edge.to == a)
                {
                    inEdgeList = true;
                    break;
                }
            }

            if (inMatrix != inAdjList || inAdjList != inEdgeList)
            {
                return false;
            }
        }
    }

    return true;
}

int Validator::degreeOf(Graph* graph, int v) const
{
    if (graph == nullptr || !graph->hasVertex(v))
    {
        return -1;
    }

    int count = 0;
    int listSize = graph->getNeighbourCount(v);
    for (int i = 0; i < listSize; i++)
    {
        int nb = graph->getNeighbour(v, i);
        if (graph->hasVertex(nb))
        {
            count++;
        }
    }
    return count;
}

int* Validator::neighboursOf(Graph* graph, int v, int& outCount) const
{
    outCount = 0;
    if (graph == nullptr || !graph->hasVertex(v))
    {
        return nullptr;
    }

    int deg = degreeOf(graph, v);
    if (deg <= 0)
    {
        return nullptr;
    }

    int* result = new int[deg];
    int listSize = graph->getNeighbourCount(v);
    int idx = 0;
    for (int i = 0; i < listSize; i++)
    {
        int nb = graph->getNeighbour(v, i);
        if (graph->hasVertex(nb))
        {
            result[idx] = nb;
            idx++;
        }
    }
    outCount = idx;
    return result;
}

bool Validator::checkAnswer(const Question& question, Graph* graph,
    int answerNumber, const int* answerSet, int answerSetCount, int answerOption) const
{
    if (graph == nullptr)
    {
        return false;
    }

    if (question.type == Q_DEGREE)
    {
        int actual = degreeOf(graph, question.vertexA);
        if (actual < 0)
        {
            return false;
        }
        return answerNumber == actual;
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        if (!graph->hasVertex(question.vertexA))
        {
            return false;
        }
        int trueCount = 0;
        int* trueNeighbours = neighboursOf(graph, question.vertexA, trueCount);
        bool ok = setsEqual(answerSet, answerSetCount, trueNeighbours, trueCount);
        delete[] trueNeighbours;
        trueNeighbours = nullptr;
        return ok;
    }
    else if (question.type == Q_MATRIX)
    {
        if (!graph->hasVertex(question.row) || !graph->hasVertex(question.col))
        {
            return false;
        }
        int actual = matrixEntryFromAdjList(graph, question.row, question.col);
        return answerNumber == actual;
    }
    else if (question.type == Q_CHOICE)
    {
        if (question.optionCount <= 0)
        {
            return false;
        }
        if (answerOption < 0 || answerOption >= question.optionCount)
        {
            return false;
        }
        return answerOption == question.expectedOption;
    }

    return false;
}

bool Validator::matchesExpected(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return false;
    }

    if (question.type == Q_DEGREE)
    {
        return checkAnswer(question, graph, question.expectedNumber, nullptr, 0, -1);
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        return checkAnswer(question, graph, -1, question.expectedSet, question.expectedSetCount, -1);
    }
    else if (question.type == Q_MATRIX)
    {
        return checkAnswer(question, graph, question.expectedNumber, nullptr, 0, -1);
    }
    else if (question.type == Q_CHOICE)
    {
        return checkAnswer(question, graph, -1, nullptr, 0, question.expectedOption);
    }

    return false;
}

bool Validator::validateTraversal(Graph* graph, int start, const int* order, int orderCount, const int* parent) const
{
    if (graph == nullptr || !graph->hasVertex(start) || order == nullptr || parent == nullptr || orderCount <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();

    // Independent reachability check from start (does not call GraphAlgorithms)
    bool* reachable = new bool[V];
    bool* seen = new bool[V];
    for (int i = 0; i < V; i++)
    {
        reachable[i] = false;
        seen[i] = false;
    }

    markReachableSkippingEdge(graph, start, -1, -1, reachable);

    int reachableCount = 0;
    for (int i = 0; i < V; i++)
    {
        if (reachable[i])
        {
            reachableCount++;
        }
    }

    bool valid = true;

    // Every reachable vertex must appear exactly once, and no unreachable vertex may appear
    if (orderCount != reachableCount || order[0] != start || parent[start] != -1)
    {
        valid = false;
    }

    if (valid)
    {
        for (int i = 0; i < orderCount; i++)
        {
            int v = order[i];
            if (!graph->hasVertex(v) || seen[v] || !reachable[v])
            {
                valid = false;
                break;
            }
            seen[v] = true;
        }
    }

    // Every non-start reachable vertex must have a parent connected by a real edge
    if (valid)
    {
        for (int v = 0; v < V; v++)
        {
            if (reachable[v])
            {
                if (v == start)
                {
                    if (parent[v] != -1)
                    {
                        valid = false;
                        break;
                    }
                }
                else
                {
                    int p = parent[v];
                    if (!graph->hasVertex(p) || !reachable[p] || matrixEntryFromAdjList(graph, p, v) != 1)
                    {
                        valid = false;
                        break;
                    }
                }
            }
            else
            {
                if (parent[v] != -1)
                {
                    valid = false;
                    break;
                }
            }
        }
    }

    delete[] reachable;
    delete[] seen;
    return valid;
}

bool Validator::validateComponents(Graph* graph, const int* componentId) const
{
    if (graph == nullptr || componentId == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    // Every edge must join two vertices with the same component id
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (!graph->hasVertex(e.from) || !graph->hasVertex(e.to))
        {
            return false;
        }
        if (componentId[e.from] != componentId[e.to])
        {
            return false;
        }
    }

    // Count distinct component ids supplied
    int* distinctIds = new int[V];
    int distinctCount = 0;
    for (int v = 0; v < V; v++)
    {
        if (componentId[v] < 0)
        {
            delete[] distinctIds;
            return false;
        }
        if (!containsValue(distinctIds, distinctCount, componentId[v]))
        {
            distinctIds[distinctCount] = componentId[v];
            distinctCount++;
        }
    }
    delete[] distinctIds;

    // Independent traversal to count components and verify exact partitioning
    int* indepComp = new int[V];
    bool* visited = new bool[V];
    for (int i = 0; i < V; i++)
    {
        indepComp[i] = -1;
        visited[i] = false;
    }

    int indepCount = 0;
    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            bool* reached = new bool[V];
            for (int j = 0; j < V; j++)
            {
                reached[j] = false;
            }
            markReachableSkippingEdge(graph, i, -1, -1, reached);
            for (int j = 0; j < V; j++)
            {
                if (reached[j])
                {
                    visited[j] = true;
                    indepComp[j] = indepCount;
                }
            }
            delete[] reached;
            indepCount++;
        }
    }

    bool valid = (distinctCount == indepCount);
    if (valid)
    {
        for (int a = 0; a < V && valid; a++)
        {
            for (int b = a + 1; b < V; b++)
            {
                bool sameIndep = (indepComp[a] == indepComp[b]);
                bool sameGiven = (componentId[a] == componentId[b]);
                if (sameIndep != sameGiven)
                {
                    valid = false;
                    break;
                }
            }
        }
    }

    delete[] indepComp;
    delete[] visited;
    return valid;
}

bool Validator::isEdgeOnCycle(Graph* graph, int edgeIndex) const
{
    if (graph == nullptr || edgeIndex < 0 || edgeIndex >= graph->getEdgeCount())
    {
        return false;
    }

    Edge e = graph->getEdge(edgeIndex);
    if (!graph->hasVertex(e.from) || !graph->hasVertex(e.to))
    {
        return false;
    }
    if (e.from == e.to)
    {
        return true;
    }

    int V = graph->getVertexCount();
    bool* reachable = new bool[V];
    for (int i = 0; i < V; i++)
    {
        reachable[i] = false;
    }

    // Remove this edge virtually and test whether the other endpoint is still reachable
    markReachableSkippingEdge(graph, e.from, e.from, e.to, reachable);
    bool onCycle = reachable[e.to];

    delete[] reachable;
    return onCycle;
}

bool Validator::validateLevel(LevelData* levelData) const
{
    string reason = "";
    return validateLevel(levelData, reason);
}

bool Validator::validateLevel(LevelData* levelData, string& errorReason) const
{
    errorReason = "";

    if (levelData == nullptr)
    {
        errorReason = "Level data is null.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    Graph* graph = levelData->getGraph();
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        errorReason = "Graph is missing or has no vertices.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    if (!representationsAgree(graph))
    {
        errorReason = "Adjacency matrix, adjacency list, and edge list do not agree.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    if (levelData->getLevelKind() == LEVEL_QUIZ)
    {
        int qCount = levelData->getQuestionCount();
        if (qCount <= 0)
        {
            errorReason = "Level contains no questions.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        for (int i = 0; i < qCount; i++)
        {
            const Question& q = levelData->getQuestion(i);
            if (!matchesExpected(q, graph))
            {
                errorReason = "Question " + to_string(i + 1) + " expected answer does not match the graph.";
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_TRAVERSAL)
    {
        int V = graph->getVertexCount();
        int E = graph->getEdgeCount();
        int startV = levelData->getStartVertex();

        if (!graph->hasVertex(startV))
        {
            errorReason = "Start vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        GraphAlgorithms algos;

        // 1. Recompute and compare BFS order and parent
        int* bfsOrder = nullptr;
        int bfsOrderCount = 0;
        int* bfsParent = nullptr;
        algos.bfs(graph, startV, bfsOrder, bfsOrderCount, bfsParent);

        bool ok = true;
        if (!validateTraversal(graph, startV, bfsOrder, bfsOrderCount, bfsParent))
        {
            errorReason = "Computed BFS traversal failed invariant validation.";
            ok = false;
        }
        else if (!arraysEqual(bfsOrder, bfsOrderCount, levelData->getExpectedBfsOrder(), levelData->getExpectedBfsOrderCount()))
        {
            errorReason = "Expected BFS order in JSON does not match computed BFS order.";
            ok = false;
        }
        else if (!arraysEqual(bfsParent, V, levelData->getExpectedBfsParent(), levelData->getExpectedBfsParentCount()))
        {
            errorReason = "Expected BFS parent array in JSON does not match computed BFS parents.";
            ok = false;
        }

        delete[] bfsOrder;
        delete[] bfsParent;
        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        // 2. Recompute and compare DFS order and parent
        int* dfsOrder = nullptr;
        int dfsOrderCount = 0;
        int* dfsParent = nullptr;
        algos.startDfs(graph, startV, dfsOrder, dfsOrderCount, dfsParent);

        if (!validateTraversal(graph, startV, dfsOrder, dfsOrderCount, dfsParent))
        {
            errorReason = "Computed DFS traversal failed invariant validation.";
            ok = false;
        }
        else if (!arraysEqual(dfsOrder, dfsOrderCount, levelData->getExpectedDfsOrder(), levelData->getExpectedDfsOrderCount()))
        {
            errorReason = "Expected DFS order in JSON does not match computed DFS order.";
            ok = false;
        }
        else if (!arraysEqual(dfsParent, V, levelData->getExpectedDfsParent(), levelData->getExpectedDfsParentCount()))
        {
            errorReason = "Expected DFS parent array in JSON does not match computed DFS parents.";
            ok = false;
        }

        delete[] dfsOrder;
        delete[] dfsParent;
        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        // 3. Recompute and compare connected components
        int* compId = nullptr;
        algos.findComponents(graph, compId);

        if (!validateComponents(graph, compId))
        {
            errorReason = "Computed connected components failed invariant validation.";
            ok = false;
        }
        else if (!arraysEqual(compId, V, levelData->getExpectedComponentId(), levelData->getExpectedComponentIdCount()))
        {
            errorReason = "Expected component IDs in JSON do not match computed components.";
            ok = false;
        }

        delete[] compId;
        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        // 4. Recompute and compare cycle flag and cycle edges
        bool actualHasCycle = algos.hasCycle(graph);
        if (actualHasCycle != levelData->getExpectedHasCycle())
        {
            errorReason = "Expected hasCycle in JSON does not match computed cycle detection.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        int* actualCycleEdges = (E > 0) ? new int[E] : nullptr;
        int actualCycleCount = 0;
        for (int i = 0; i < E; i++)
        {
            if (isEdgeOnCycle(graph, i))
            {
                actualCycleEdges[actualCycleCount] = i;
                actualCycleCount++;
            }
        }

        bool cycleEdgesMatch = setsEqual(actualCycleEdges, actualCycleCount,
            levelData->getExpectedCycleEdges(), levelData->getExpectedCycleEdgesCount());
        delete[] actualCycleEdges;

        if (!cycleEdgesMatch)
        {
            errorReason = "Expected cycle edges in JSON do not match computed cycle edges.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        return true;
    }

    errorReason = "Unknown level kind.";
    cout << "Validation failed: " << errorReason << endl;
    return false;
}

string Validator::getReferenceAnswer(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return "";
    }

    if (question.type == Q_DEGREE)
    {
        return to_string(degreeOf(graph, question.vertexA));
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        int count = 0;
        int* nbs = neighboursOf(graph, question.vertexA, count);
        if (count == 0 || nbs == nullptr)
        {
            delete[] nbs;
            return "None";
        }
        string out = "";
        for (int i = 0; i < count; i++)
        {
            if (i > 0)
            {
                out += ", ";
            }
            Vertex v = graph->getVertex(nbs[i]);
            out += to_string(v.id) + " (" + v.label + ")";
        }
        delete[] nbs;
        nbs = nullptr;
        return out;
    }
    else if (question.type == Q_MATRIX)
    {
        return to_string(matrixEntryFromAdjList(graph, question.row, question.col));
    }
    else if (question.type == Q_CHOICE)
    {
        if (question.options != nullptr && question.expectedOption >= 0 && question.expectedOption < question.optionCount)
        {
            return question.options[question.expectedOption];
        }
    }
    return "";
}

string Validator::getExplanation(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return "";
    }

    if (question.type == Q_DEGREE)
    {
        Vertex v = graph->getVertex(question.vertexA);
        int count = 0;
        int* nbs = neighboursOf(graph, question.vertexA, count);
        string listStr = formatDistrictList(graph, nbs, count);
        delete[] nbs;
        nbs = nullptr;

        if (count == 0)
        {
            return v.label + " has 0 streets, so its degree is 0.";
        }
        string streetWord = (count == 1) ? " street" : " streets";
        return v.label + " has " + to_string(count) + streetWord + " (to " + listStr + "), so its degree is " + to_string(count) + ".";
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        Vertex v = graph->getVertex(question.vertexA);
        int count = 0;
        int* nbs = neighboursOf(graph, question.vertexA, count);
        string listStr = formatDistrictList(graph, nbs, count);
        delete[] nbs;
        nbs = nullptr;

        if (count == 0)
        {
            return v.label + " has no directly connected districts.";
        }
        return v.label + " is directly connected to " + listStr + ".";
    }
    else if (question.type == Q_MATRIX)
    {
        Vertex r = graph->getVertex(question.row);
        Vertex c = graph->getVertex(question.col);
        int val = matrixEntryFromAdjList(graph, question.row, question.col);
        if (val == 1)
        {
            return "matrix[" + to_string(r.id) + "][" + to_string(c.id) + "] = 1 because a street links " + r.label + " and " + c.label + ".";
        }
        return "matrix[" + to_string(r.id) + "][" + to_string(c.id) + "] = 0 because there is no street between " + r.label + " and " + c.label + ".";
    }
    else if (question.type == Q_CHOICE)
    {
        return "An adjacency matrix can be checked at matrix[u][v] directly, which takes constant (O(1)) time.";
    }
    return "";
}
