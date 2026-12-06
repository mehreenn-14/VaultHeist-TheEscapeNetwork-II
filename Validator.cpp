#include "Validator.h"
#include "GraphAlgorithms.h"
#include "StepLog.h"
#include "kruskalandunionfind.h"
#include "prim.h"
#include "kahns_algorithm.h"
#include "Bipartite_check.h"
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

// BFS ignoring one edge to see if endpoints still connect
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

// mark all nodes reachable following edge directions
void Validator::markDirectedReachable(Graph* graph, int start, bool* reachable) const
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

        int outCount = graph->getOutCount(curr);
        for (int i = 0; i < outCount; i++)
        {
            int nb = graph->getOutNeighbour(curr, i);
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

bool Validator::findMinOutEdgeWeight(Graph* graph, int u, int v, int& outWeight) const
{
    if (graph == nullptr || !graph->hasVertex(u) || !graph->hasVertex(v))
    {
        return false;
    }

    bool found = false;
    int bestW = INF;
    int outCount = graph->getOutCount(u);
    for (int i = 0; i < outCount; i++)
    {
        if (graph->getOutNeighbour(u, i) == v)
        {
            int eIdx = graph->getOutEdgeIndex(u, i);
            int w = graph->getEdge(eIdx).weight;
            if (!found || w < bestW)
            {
                bestW = w;
                found = true;
            }
        }
    }

    if (found)
    {
        outWeight = bestW;
    }
    return found;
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

// make sure adj list, matrix, and edge list all match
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

// check BFS/DFS order has no duplicates and valid parents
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

// check component IDs are valid and edges stay in same group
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

// edge is on a cycle if its endpoints still connect without it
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

// verify dijkstra distances and parent links
bool Validator::validateDijkstraResult(Graph* graph, int source, const int* dist, const int* previous) const
{
    if (graph == nullptr || dist == nullptr || previous == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    // Dijkstra requires all street costs to be non-negative
    for (int i = 0; i < E; i++)
    {
        if (graph->getEdge(i).weight < 0)
        {
            return false;
        }
    }

    if (dist[source] != 0 || previous[source] != -1)
    {
        return false;
    }

    // Independent directed reachability check from source
    bool* reachable = new bool[V];
    for (int i = 0; i < V; i++)
    {
        reachable[i] = false;
    }
    markDirectedReachable(graph, source, reachable);

    bool valid = true;

    // Every vertex with a previous p must satisfy dist[v] == dist[p] + cost(p, v)
    for (int v = 0; v < V && valid; v++)
    {
        if (!reachable[v])
        {
            if (dist[v] != INF || previous[v] != -1)
            {
                valid = false;
            }
            continue;
        }

        if (dist[v] == INF)
        {
            valid = false;
            break;
        }

        if (v != source)
        {
            int p = previous[v];
            if (!graph->hasVertex(p) || dist[p] == INF)
            {
                valid = false;
                break;
            }

            bool matchedEdge = false;
            int outCount = graph->getOutCount(p);
            for (int k = 0; k < outCount; k++)
            {
                if (graph->getOutNeighbour(p, k) == v)
                {
                    int eIdx = graph->getOutEdgeIndex(p, k);
                    int w = graph->getEdge(eIdx).weight;
                    if (dist[v] == dist[p] + w)
                    {
                        matchedEdge = true;
                        break;
                    }
                }
            }
            if (!matchedEdge)
            {
                valid = false;
                break;
            }
        }
    }

    // Optimality condition: for every street (u -> v, w) with dist[u] != INF, dist[v] <= dist[u] + w
    for (int i = 0; i < E && valid; i++)
    {
        Edge e = graph->getEdge(i);
        if (dist[e.from] != INF && dist[e.to] > dist[e.from] + e.weight)
        {
            valid = false;
            break;
        }
        if (!e.directed && dist[e.to] != INF && dist[e.from] > dist[e.to] + e.weight)
        {
            valid = false;
            break;
        }
    }

    delete[] reachable;
    return valid;
}

// check driven path uses valid edges and matches total cost
bool Validator::validateRoute(Graph* graph, int source, const int* route, int routeLength, int routeCost,
    int target, const int* dist) const
{
    if (graph == nullptr || route == nullptr || routeLength <= 0 || !graph->hasVertex(source))
    {
        return false;
    }

    if (route[0] != source)
    {
        return false;
    }

    int sum = 0;
    for (int i = 0; i < routeLength - 1; i++)
    {
        int u = route[i];
        int v = route[i + 1];
        int w = 0;
        if (!findMinOutEdgeWeight(graph, u, v, w))
        {
            return false;
        }
        sum += w;
    }

    if (sum != routeCost)
    {
        return false;
    }

    if (target >= 0 && graph->hasVertex(target) && route[routeLength - 1] == target && dist != nullptr)
    {
        if (dist[target] == INF || routeCost < dist[target])
        {
            return false;
        }
    }

    return true;
}

// verify bellman-ford distances or negative cycle result
bool Validator::validateBellmanFordResult(Graph* graph, int source, const int* dist, bool negativeCycleFlag) const
{
    if (graph == nullptr || dist == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    if (negativeCycleFlag)
    {
        // At least one reachable street must still be relaxable after V - 1 passes
        for (int i = 0; i < E; i++)
        {
            Edge e = graph->getEdge(i);
            if (dist[e.from] != INF && dist[e.from] + e.weight < dist[e.to])
            {
                return true;
            }
            if (!e.directed && dist[e.to] != INF && dist[e.to] + e.weight < dist[e.from])
            {
                return true;
            }
        }
        return false;
    }

    if (dist[source] != 0)
    {
        return false;
    }

    bool* reachable = new bool[V];
    for (int i = 0; i < V; i++)
    {
        reachable[i] = false;
    }
    markDirectedReachable(graph, source, reachable);

    bool valid = true;
    for (int v = 0; v < V; v++)
    {
        if (reachable[v] && dist[v] == INF)
        {
            valid = false;
            break;
        }
        if (!reachable[v] && dist[v] != INF)
        {
            valid = false;
            break;
        }
    }

    // No street can be relaxed when there is no reachable negative cycle
    for (int i = 0; i < E && valid; i++)
    {
        Edge e = graph->getEdge(i);
        if (dist[e.from] != INF && dist[e.to] > dist[e.from] + e.weight)
        {
            valid = false;
            break;
        }
        if (!e.directed && dist[e.to] != INF && dist[e.from] > dist[e.to] + e.weight)
        {
            valid = false;
            break;
        }
    }

    delete[] reachable;
    return valid;
}

// check every reachable node from source can still reach target
bool Validator::hasNoDeadEnds(Graph* graph, int source, int target) const
{
    if (graph == nullptr || !graph->hasVertex(source) || !graph->hasVertex(target))
    {
        return false;
    }

    int V = graph->getVertexCount();
    bool* fromSource = new bool[V];
    for (int i = 0; i < V; i++)
    {
        fromSource[i] = false;
    }
    markDirectedReachable(graph, source, fromSource);

    bool ok = fromSource[target];
    bool* fromV = new bool[V];
    for (int v = 0; v < V && ok; v++)
    {
        if (!fromSource[v])
        {
            continue;
        }
        for (int j = 0; j < V; j++)
        {
            fromV[j] = false;
        }
        markDirectedReachable(graph, v, fromV);
        if (!fromV[target])
        {
            ok = false;
        }
    }

    delete[] fromSource;
    delete[] fromV;
    return ok;
}

// DFS helper using 3-color states to detect a directed cycle
bool Validator::dfsDirectedCycleHelper(Graph* graph, int u, int* state) const
{
    state[u] = 1;
    int outCount = graph->getOutCount(u);
    for (int i = 0; i < outCount; i++)
    {
        int eIdx = graph->getOutEdgeIndex(u, i);
        Edge e = graph->getEdge(eIdx);
        if (!e.directed)
        {
            continue;
        }
        int v = e.to;
        if (state[v] == 1)
        {
            return true;
        }
        if (state[v] == 0 && dfsDirectedCycleHelper(graph, v, state))
        {
            return true;
        }
    }
    state[u] = 2;
    return false;
}

// check selected edges have V-1 edges, match weight, and connect all nodes
bool Validator::validateSpanningTree(Graph* graph, const int* edgeIds, int edgeCount, int claimedWeight, string& reason) const
{
    reason = "";
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        reason = "Invalid graph.";
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    if (V == 1)
    {
        if (edgeCount != 0 || claimedWeight != 0)
        {
            reason = "Single-vertex spanning tree must have 0 edges and weight 0.";
            return false;
        }
        return true;
    }

    if (edgeCount != V - 1 || edgeIds == nullptr)
    {
        reason = "A spanning tree on " + to_string(V) + " vertices must have " + to_string(V - 1) + " edges.";
        return false;
    }

    bool* usedEdge = new bool[E > 0 ? E : 1];
    for (int i = 0; i < E; i++)
    {
        usedEdge[i] = false;
    }

    int sumW = 0;
    for (int i = 0; i < edgeCount; i++)
    {
        int eid = edgeIds[i];
        if (eid < 0 || eid >= E)
        {
            delete[] usedEdge;
            reason = "Edge index out of range.";
            return false;
        }
        if (usedEdge[eid])
        {
            delete[] usedEdge;
            reason = "Duplicate edge in spanning tree.";
            return false;
        }
        Edge e = graph->getEdge(eid);
        if (e.from == e.to)
        {
            delete[] usedEdge;
            reason = "Self-loop cannot belong to a spanning tree.";
            return false;
        }
        usedEdge[eid] = true;
        sumW += e.weight;
    }

    if (sumW != claimedWeight)
    {
        delete[] usedEdge;
        reason = "Claimed weight " + to_string(claimedWeight) + " does not match actual sum " + to_string(sumW) + ".";
        return false;
    }

    bool* visited = new bool[V];
    int* q = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }
    int front = 0;
    int rear = 0;
    visited[0] = true;
    q[rear++] = 0;

    while (front < rear)
    {
        int u = q[front++];
        for (int i = 0; i < edgeCount; i++)
        {
            Edge e = graph->getEdge(edgeIds[i]);
            int other = -1;
            if (e.from == u) other = e.to;
            else if (e.to == u) other = e.from;
            if (other >= 0 && !visited[other])
            {
                visited[other] = true;
                q[rear++] = other;
            }
        }
    }

    bool allReached = (rear == V);
    delete[] visited;
    delete[] q;
    delete[] usedEdge;

    if (!allReached)
    {
        reason = "Selected edges do not connect all vertices (or contain a cycle).";
        return false;
    }

    return true;
}

// verify MST or spanning forest has no cycles and matches total weight
bool Validator::validateMST(Graph* graph, const MSTResult& res, string& reason) const
{
    reason = "";
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        reason = "Invalid graph.";
        return false;
    }

    if (res.isSpanningTree)
    {
        return validateSpanningTree(graph, res.edgeIds, res.edgeCount, res.totalWeight, reason);
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    UnionFind uf(V);
    bool* usedEdge = new bool[E > 0 ? E : 1];
    for (int i = 0; i < E; i++) usedEdge[i] = false;

    int sumW = 0;
    for (int i = 0; i < res.edgeCount; i++)
    {
        int eid = res.edgeIds[i];
        if (eid < 0 || eid >= E || usedEdge[eid])
        {
            delete[] usedEdge;
            reason = "Invalid or duplicate edge in spanning forest.";
            return false;
        }
        usedEdge[eid] = true;
        Edge e = graph->getEdge(eid);
        if (!uf.unionSets(e.from, e.to))
        {
            delete[] usedEdge;
            reason = "Cycle detected in spanning forest.";
            return false;
        }
        sumW += e.weight;
    }
    delete[] usedEdge;

    if (sumW != res.totalWeight)
    {
        reason = "Spanning forest weight mismatch.";
        return false;
    }
    return true;
}

bool Validator::validateMSTAgreement(const MSTResult& a, const MSTResult& b) const
{
    return (a.isSpanningTree == b.isSpanningTree) && (a.totalWeight == b.totalWeight);
}

// check order has all vertices once and every directed edge goes forward
bool Validator::validateTopologicalOrder(Graph* graph, const int* order, int orderCount, string& reason) const
{
    reason = "";
    if (graph == nullptr || order == nullptr || graph->getVertexCount() <= 0)
    {
        reason = "Invalid graph or empty order.";
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    if (orderCount != V)
    {
        reason = "Topological order must include all " + to_string(V) + " vertices.";
        return false;
    }

    int* pos = new int[V];
    for (int i = 0; i < V; i++) pos[i] = -1;

    for (int i = 0; i < V; i++)
    {
        int v = order[i];
        if (v < 0 || v >= V || pos[v] != -1)
        {
            delete[] pos;
            reason = "Invalid or duplicate vertex in topological order.";
            return false;
        }
        pos[v] = i;
    }

    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (!e.directed)
        {
            delete[] pos;
            reason = "Topological sort requires directed edges.";
            return false;
        }
        if (pos[e.from] >= pos[e.to])
        {
            delete[] pos;
            reason = "Edge " + to_string(e.from) + " -> " + to_string(e.to) + " violated.";
            return false;
        }
    }

    delete[] pos;
    return true;
}

// check for a directed cycle across all nodes using DFS
bool Validator::hasDirectedCycleDFS(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    for (int i = 0; i < E; i++)
    {
        if (!graph->getEdge(i).directed)
        {
            return true;
        }
    }

    int* state = new int[V];
    for (int i = 0; i < V; i++) state[i] = 0;

    bool hasCycle = false;
    for (int i = 0; i < V; i++)
    {
        if (state[i] == 0 && dfsDirectedCycleHelper(graph, i, state))
        {
            hasCycle = true;
            break;
        }
    }

    delete[] state;
    return hasCycle;
}

// check every node has team 0 or 1 and no edge shares the same team
bool Validator::validateBipartiteColoring(Graph* graph, const int* color, string& reason) const
{
    reason = "";
    if (graph == nullptr || color == nullptr || graph->getVertexCount() <= 0)
    {
        reason = "Invalid graph or colouring.";
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    for (int v = 0; v < V; v++)
    {
        if (color[v] != 0 && color[v] != 1)
        {
            reason = "Vertex " + to_string(v) + " is not assigned to Team Red (0) or Team Blue (1).";
            return false;
        }
    }

    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (color[e.from] == color[e.to])
        {
            reason = "Conflict on edge " + to_string(e.from) + " - " + to_string(e.to) + " (same team).";
            return false;
        }
    }

    return true;
}

// try all 2^V team splits to independently verify bipartiteness
int Validator::bruteForceBipartite(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return 1;
    }
    int V = graph->getVertexCount();
    if (V > 16)
    {
        return -1;
    }
    int E = graph->getEdgeCount();
    int totalMasks = 1 << V;
    for (int mask = 0; mask < totalMasks; mask++)
    {
        bool ok = true;
        for (int i = 0; i < E; i++)
        {
            Edge e = graph->getEdge(i);
            int c1 = (mask >> e.from) & 1;
            int c2 = (mask >> e.to) & 1;
            if (c1 == c2)
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            return 1;
        }
    }
    return 0;
}

// count connected components on the full graph
int Validator::countComponents(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return 0;
    }

    int V = graph->getVertexCount();
    bool* visited = new bool[V];
    int* queue = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }

    int count = 0;
    for (int start = 0; start < V; start++)
    {
        if (visited[start])
        {
            continue;
        }

        // Plain BFS over this connected component
        int front = 0;
        int rear = 0;
        queue[rear] = start;
        rear++;
        visited[start] = true;

        while (front < rear)
        {
            int current = queue[front];
            front++;

            int deg = graph->getNeighbourCount(current);
            for (int i = 0; i < deg; i++)
            {
                int nb = graph->getNeighbour(current, i);
                if (graph->hasVertex(nb) && !visited[nb])
                {
                    visited[nb] = true;
                    queue[rear] = nb;
                    rear++;
                }
            }
        }
        count++;
    }

    delete[] visited;
    delete[] queue;
    return count;
}

// count connected components after removing one vertex
int Validator::countWithoutVertex(Graph* graph, int v) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return 0;
    }

    int V = graph->getVertexCount();
    bool* visited = new bool[V];
    int* queue = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }

    int count = 0;
    for (int start = 0; start < V; start++)
    {
        if (start == v || visited[start])
        {
            continue;
        }

        // Plain BFS skipping the removed district v
        int front = 0;
        int rear = 0;
        queue[rear] = start;
        rear++;
        visited[start] = true;

        while (front < rear)
        {
            int current = queue[front];
            front++;

            int deg = graph->getNeighbourCount(current);
            for (int i = 0; i < deg; i++)
            {
                int nb = graph->getNeighbour(current, i);
                if (nb == v)
                {
                    continue;
                }
                if (graph->hasVertex(nb) && !visited[nb])
                {
                    visited[nb] = true;
                    queue[rear] = nb;
                    rear++;
                }
            }
        }
        count++;
    }

    delete[] visited;
    delete[] queue;
    return count;
}

// count connected components after removing one edge
int Validator::countWithoutEdge(Graph* graph, int e) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return 0;
    }

    int V = graph->getVertexCount();
    bool* visited = new bool[V];
    int* queue = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }

    int count = 0;
    for (int start = 0; start < V; start++)
    {
        if (visited[start])
        {
            continue;
        }

        // Plain BFS skipping the removed street e
        int front = 0;
        int rear = 0;
        queue[rear] = start;
        rear++;
        visited[start] = true;

        while (front < rear)
        {
            int current = queue[front];
            front++;

            int deg = graph->getNeighbourCount(current);
            for (int i = 0; i < deg; i++)
            {
                int edgeIdx = graph->getOutEdgeIndex(current, i);
                if (edgeIdx == e)
                {
                    continue;
                }
                int nb = graph->getNeighbour(current, i);
                if (graph->hasVertex(nb) && !visited[nb])
                {
                    visited[nb] = true;
                    queue[rear] = nb;
                    rear++;
                }
            }
        }
        count++;
    }

    delete[] visited;
    delete[] queue;
    return count;
}

// verify bridges and cut vertices by removing each one
bool Validator::checkCutPoints(Graph* graph, CutResult& result) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    if (result.getVertexCount() != V || result.getEdgeCount() != E)
    {
        return false;
    }

    int baseComps = countComponents(graph);

    // Every street is a bridge iff removing it increases the number of components
    for (int e = 0; e < E; e++)
    {
        bool removedSplits = (countWithoutEdge(graph, e) > baseComps);
        if (removedSplits != result.getIsBridge(e))
        {
            return false;
        }
    }

    // Every district is a cut vertex iff removing it increases the number of components
    for (int v = 0; v < V; v++)
    {
        bool removedSplits = (countWithoutVertex(graph, v) > baseComps);
        if (removedSplits != result.getIsCutVertex(v))
        {
            return false;
        }
    }

    return true;
}

// sum capacities of edges going from S side to T side
int Validator::cutValue(Graph* graph, const bool side[]) const
{
    if (graph == nullptr || side == nullptr)
    {
        return 0;
    }

    int E = graph->getEdgeCount();
    int total = 0;
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (!graph->hasVertex(e.from) || !graph->hasVertex(e.to))
        {
            continue;
        }
        if (side[e.from] && !side[e.to])
        {
            total = total + e.capacity;
        }
        if (!e.directed && side[e.to] && !side[e.from])
        {
            total = total + e.capacity;
        }
    }
    return total;
}

// check capacity limits, flow conservation, and max-flow equals min-cut
bool Validator::checkMaxFlow(Graph* graph, int source, int sink, FlowResult& result) const
{
    if (graph == nullptr || !graph->hasVertex(source) || !graph->hasVertex(sink) || source == sink)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    if (result.getVertexCount() != V || result.flow == nullptr || result.cutSet == nullptr || result.maxFlow < 0)
    {
        return false;
    }

    // Build capacity matrix independently from the graph's streets
    int** cap = new int*[V];
    for (int i = 0; i < V; i++)
    {
        cap[i] = new int[V];
        for (int j = 0; j < V; j++)
        {
            cap[i][j] = 0;
        }
    }
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (graph->hasVertex(e.from) && graph->hasVertex(e.to) && e.capacity > 0)
        {
            cap[e.from][e.to] = cap[e.from][e.to] + e.capacity;
            if (!e.directed && e.from != e.to)
            {
                cap[e.to][e.from] = cap[e.to][e.from] + e.capacity;
            }
        }
    }

    bool ok = true;

    // (1) Capacity constraints: 0 <= flow <= capacity on every pair (u, v)
    for (int u = 0; u < V && ok; u++)
    {
        for (int v = 0; v < V; v++)
        {
            int f = result.flow[u][v];
            if (f < 0 || f > cap[u][v])
            {
                ok = false;
                break;
            }
        }
    }

    // (2) Flow conservation at every intermediate district (inflow == outflow)
    for (int v = 0; v < V && ok; v++)
    {
        if (v == source || v == sink)
        {
            continue;
        }
        int inflow = 0;
        int outflow = 0;
        for (int u = 0; u < V; u++)
        {
            inflow = inflow + result.flow[u][v];
            outflow = outflow + result.flow[v][u];
        }
        if (inflow != outflow)
        {
            ok = false;
        }
    }

    // (3) Net outflow from source equals maxFlow and equals net inflow into sink
    if (ok)
    {
        int srcOut = 0;
        int srcIn = 0;
        int snkOut = 0;
        int snkIn = 0;
        for (int u = 0; u < V; u++)
        {
            srcOut = srcOut + result.flow[source][u];
            srcIn = srcIn + result.flow[u][source];
            snkOut = snkOut + result.flow[sink][u];
            snkIn = snkIn + result.flow[u][sink];
        }
        if (srcOut - srcIn != result.maxFlow || snkIn - snkOut != result.maxFlow)
        {
            ok = false;
        }
    }

    // (4) Source is in cutSet, sink is not, and cutValue(cutSet) == maxFlow
    if (ok)
    {
        if (!result.cutSet[source] || result.cutSet[sink])
        {
            ok = false;
        }
        else if (cutValue(graph, result.cutSet) != result.maxFlow)
        {
            ok = false;
        }
    }

    for (int i = 0; i < V; i++)
    {
        delete[] cap[i];
    }
    delete[] cap;
    return ok;
}

bool Validator::validateLevel(LevelData* levelData) const
{
    string reason = "";
    return validateLevel(levelData, reason);
}

// check loaded level graph and verify expected answers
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
        algos.findConnectedComponents(graph, compId);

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

    if (levelData->getLevelKind() == LEVEL_DIJKSTRA)
    {
        int V = graph->getVertexCount();
        int E = graph->getEdgeCount();
        int src = levelData->getSource();
        int tgt = levelData->getTarget();

        if (!graph->hasVertex(src) || !graph->hasVertex(tgt))
        {
            errorReason = "Source or target vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        for (int i = 0; i < E; i++)
        {
            if (graph->getEdge(i).weight < 0)
            {
                errorReason = "Dijkstra level contains a negative street cost.";
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
        }

        if (!hasNoDeadEnds(graph, src, tgt))
        {
            errorReason = "Dijkstra level graph contains a dead-end district that cannot reach the target.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        GraphAlgorithms algos;
        int* dist = new int[V];
        int* previous = new int[V];
        bool ranOk = algos.dijkstra(graph, src, dist, previous);

        bool ok = true;
        if (!ranOk || !validateDijkstraResult(graph, src, dist, previous))
        {
            errorReason = "Computed Dijkstra distances failed invariant validation.";
            ok = false;
        }

        const int* expDist = levelData->getExpectedDist();
        int expDistCount = levelData->getExpectedDistCount();
        if (ok && (expDist == nullptr || expDistCount != V))
        {
            errorReason = "Expected distance array length does not match vertex count.";
            ok = false;
        }

        for (int v = 0; v < V && ok; v++)
        {
            int expectedVal = (expDist[v] == -1) ? INF : expDist[v];
            if (dist[v] != expectedVal)
            {
                errorReason = "Expected dist[" + to_string(v) + "] in JSON does not match computed Dijkstra distance.";
                ok = false;
            }
        }

        int expOptCost = levelData->getExpectedOptimalCost();
        if (ok && (dist[tgt] == INF || dist[tgt] != expOptCost))
        {
            errorReason = "Expected optimal cost in JSON does not match computed shortest path cost.";
            ok = false;
        }

        const int* expPath = levelData->getExpectedOptimalPath();
        int expPathLen = levelData->getExpectedOptimalPathCount();
        if (ok)
        {
            if (expPath == nullptr || expPathLen <= 0 || expPath[expPathLen - 1] != tgt ||
                !validateRoute(graph, src, expPath, expPathLen, expOptCost, tgt, dist))
            {
                errorReason = "Expected optimal path in JSON is not a valid minimum-cost route to target.";
                ok = false;
            }
        }

        delete[] dist;
        delete[] previous;

        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_BELLMAN)
    {
        int V = graph->getVertexCount();
        int src = levelData->getSource();
        if (!graph->hasVertex(src))
        {
            errorReason = "Bellman-Ford source vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        GraphAlgorithms algos;
        int* dist = new int[V];
        int* previous = new int[V];
        bool actualNegCycle = algos.bellmanFord(graph, src, dist, previous);

        bool ok = true;
        if (!validateBellmanFordResult(graph, src, dist, actualNegCycle))
        {
            errorReason = "Computed Bellman-Ford result failed invariant validation.";
            ok = false;
        }
        else if (actualNegCycle != levelData->getExpectedNegativeCycle())
        {
            errorReason = "Expected negative-cycle flag in JSON does not match Bellman-Ford result.";
            ok = false;
        }
        else if (!actualNegCycle)
        {
            const int* expDist = levelData->getExpectedDist();
            int expDistCount = levelData->getExpectedDistCount();
            if (expDist == nullptr || expDistCount != V)
            {
                errorReason = "Expected distance array missing or wrong length for Bellman-Ford level.";
                ok = false;
            }
            else
            {
                for (int v = 0; v < V; v++)
                {
                    int expectedVal = (expDist[v] == -1) ? INF : expDist[v];
                    if (dist[v] != expectedVal)
                    {
                        errorReason = "Expected dist[" + to_string(v) + "] in JSON does not match Bellman-Ford distance.";
                        ok = false;
                        break;
                    }
                }
            }
        }

        delete[] dist;
        delete[] previous;

        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_CUTPOINTS)
    {
        int V = graph->getVertexCount();
        int E = graph->getEdgeCount();
        int startV = levelData->getStart();
        if (!graph->hasVertex(startV))
        {
            errorReason = "Cut-points start vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        GraphAlgorithms algos;
        CutResult cutRes(V, E);
        algos.findCutPoints(graph, cutRes);

        bool ok = true;
        if (!checkCutPoints(graph, cutRes))
        {
            errorReason = "Computed bridges or cut vertices failed removal check.";
            ok = false;
        }

        if (ok && !arraysEqual(cutRes.disc, V, levelData->getExpectedDisc(), levelData->getExpectedDiscCount()))
        {
            errorReason = "Expected disc array in JSON does not match DFS discovery times.";
            ok = false;
        }

        if (ok && !arraysEqual(cutRes.low, V, levelData->getExpectedLow(), levelData->getExpectedLowCount()))
        {
            errorReason = "Expected low array in JSON does not match DFS low-link values.";
            ok = false;
        }

        int* actualBridges = (E > 0) ? new int[E] : nullptr;
        int actualBridgeCount = 0;
        for (int e = 0; e < E; e++)
        {
            if (cutRes.getIsBridge(e))
            {
                actualBridges[actualBridgeCount] = e;
                actualBridgeCount++;
            }
        }
        if (ok && !setsEqual(actualBridges, actualBridgeCount,
            levelData->getExpectedBridges(), levelData->getExpectedBridgesCount()))
        {
            errorReason = "Expected bridges in JSON do not match computed bridges.";
            ok = false;
        }
        delete[] actualBridges;

        int* actualCuts = new int[V];
        int actualCutCount = 0;
        for (int v = 0; v < V; v++)
        {
            if (cutRes.getIsCutVertex(v))
            {
                actualCuts[actualCutCount] = v;
                actualCutCount++;
            }
        }
        if (ok && !setsEqual(actualCuts, actualCutCount,
            levelData->getExpectedCutVertices(), levelData->getExpectedCutVerticesCount()))
        {
            errorReason = "Expected cut vertices in JSON do not match computed cut vertices.";
            ok = false;
        }
        delete[] actualCuts;

        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_MAXFLOW)
    {
        int V = graph->getVertexCount();
        int src = levelData->getSource();
        int snk = levelData->getSink();
        if (!graph->hasVertex(src) || !graph->hasVertex(snk) || src == snk)
        {
            errorReason = "Max-flow source or sink vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        GraphAlgorithms algos;
        FlowResult flowRes(V);
        int computedFlow = algos.edmondsKarp(graph, src, snk, flowRes);

        bool ok = true;
        if (!checkMaxFlow(graph, src, snk, flowRes))
        {
            errorReason = "Computed Edmonds-Karp flow failed max-flow / min-cut validation.";
            ok = false;
        }
        else if (computedFlow != levelData->getExpectedMaxFlow())
        {
            errorReason = "Expected max flow in JSON does not match computed maximum flow.";
            ok = false;
        }
        else if (levelData->getExpectedCutValue() != computedFlow)
        {
            errorReason = "Expected cut value in JSON does not equal computed maximum flow.";
            ok = false;
        }

        // Verify expectedCutSet matches the computed min cut and has expectedCutValue
        if (ok)
        {
            const int* expCut = levelData->getExpectedCutSet();
            int expCutCount = levelData->getExpectedCutSetCount();
            bool* expSide = new bool[V];
            for (int i = 0; i < V; i++)
            {
                expSide[i] = false;
            }
            for (int i = 0; i < expCutCount; i++)
            {
                if (!graph->hasVertex(expCut[i]))
                {
                    ok = false;
                    errorReason = "Expected cut set contains an out-of-range district.";
                    break;
                }
                expSide[expCut[i]] = true;
            }
            if (ok && (!expSide[src] || expSide[snk] || cutValue(graph, expSide) != levelData->getExpectedCutValue()))
            {
                ok = false;
                errorReason = "Expected cut set in JSON does not produce expectedCutValue.";
            }

            int* actualCut = new int[V];
            int actualCutCount = 0;
            for (int v = 0; v < V; v++)
            {
                if (flowRes.isInCut(v))
                {
                    actualCut[actualCutCount] = v;
                    actualCutCount++;
                }
            }
            if (ok && !setsEqual(actualCut, actualCutCount, expCut, expCutCount))
            {
                ok = false;
                errorReason = "Expected cut set in JSON does not match computed min-cut source side.";
            }

            delete[] expSide;
            delete[] actualCut;
        }

        if (!ok)
        {
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_KRUSKAL || levelData->getLevelKind() == LEVEL_PRIM)
    {
        int startV = levelData->getStartVertex();
        if (levelData->getLevelKind() == LEVEL_PRIM && !graph->hasVertex(startV))
        {
            errorReason = "Prim start vertex is out of range.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }

        MSTResult kRes, pRes;
        StepLog kLog, pLog;
        bool kOk = runKruskal(*graph, kRes, kLog);
        bool pOk = runPrim(*graph, startV, pRes, pLog);

        string reason = "";
        if (!kOk || !validateMST(graph, kRes, reason))
        {
            errorReason = "Kruskal validation failed: " + reason;
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (!pOk || !validateMST(graph, pRes, reason))
        {
            errorReason = "Prim validation failed: " + reason;
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (!validateMSTAgreement(kRes, pRes))
        {
            errorReason = "Kruskal and Prim total MST weights disagree.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (kRes.totalWeight != levelData->getExpectedMstWeight())
        {
            errorReason = "Expected MST weight in JSON does not match computed MST weight.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (!validateSpanningTree(graph, levelData->getExpectedMstEdges(), levelData->getExpectedMstEdgesCount(),
            levelData->getExpectedMstWeight(), reason))
        {
            errorReason = "Expected MST edges in JSON failed validation: " + reason;
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_KAHN)
    {
        TopoResult tRes;
        StepLog tLog;
        bool okKahn = runKahn(*graph, tRes, tLog);
        bool dfsCyc = hasDirectedCycleDFS(graph);

        if (tRes.hasCycle != dfsCyc || okKahn == dfsCyc)
        {
            errorReason = "Kahn cycle detection disagrees with independent DFS cycle check.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (tRes.hasCycle != levelData->getExpectedHasDirectedCycle())
        {
            errorReason = "Expected cycle flag in JSON does not match Kahn result.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (!tRes.hasCycle)
        {
            string reason = "";
            if (!validateTopologicalOrder(graph, tRes.order, tRes.count, reason))
            {
                errorReason = "Computed topological order invalid: " + reason;
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
            if (!validateTopologicalOrder(graph, levelData->getExpectedTopoOrder(), levelData->getExpectedTopoOrderCount(), reason))
            {
                errorReason = "Expected topological order in JSON invalid: " + reason;
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
        }
        return true;
    }

    if (levelData->getLevelKind() == LEVEL_BIPARTITE)
    {
        BipartiteResult bRes;
        StepLog bLog;
        bool okBip = runBipartiteCheck(*graph, bRes, bLog);
        int brute = bruteForceBipartite(graph);
        if (brute != -1 && ((brute == 1) != okBip))
        {
            errorReason = "Bipartite BFS disagrees with brute-force check.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (okBip != levelData->getExpectedIsBipartite())
        {
            errorReason = "Expected bipartite flag in JSON does not match bipartite BFS.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
        if (okBip)
        {
            string reason = "";
            if (!validateBipartiteColoring(graph, bRes.color, reason))
            {
                errorReason = "Computed bipartite colouring invalid: " + reason;
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
            if (!validateBipartiteColoring(graph, levelData->getExpectedBipartiteColors(), reason))
            {
                errorReason = "Expected bipartite colouring in JSON invalid: " + reason;
                cout << "Validation failed: " << errorReason << endl;
                return false;
            }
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
