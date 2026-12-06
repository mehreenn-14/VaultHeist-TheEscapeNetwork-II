#include "GraphAlgorithms.h"
#include "MinHeap.h"
#include <iostream>
using namespace std;

// BFS based on lab task1.cpp. Time complexity: O(V + E) using adjacency lists.
void GraphAlgorithms::bfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const
{
    order = nullptr;
    parent = nullptr;
    orderCount = 0;

    if (graph == nullptr || !graph->hasVertex(start))
    {
        return;
    }

    int vertices = graph->getVertexCount();
    bool* visited = new bool[vertices];
    order = new int[vertices];
    parent = new int[vertices];

    for (int i = 0; i < vertices; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    int* queue = new int[vertices];
    int front = 0;
    int rear = 0;

    queue[rear] = start;
    rear++;
    visited[start] = true;

    while (front < rear)
    {
        int current = queue[front];
        front++;

        order[orderCount] = current;
        orderCount++;

        int deg = graph->getNeighbourCount(current);
        for (int i = 0; i < deg; i++)
        {
            int neighbor = graph->getNeighbour(current, i);
            if (!visited[neighbor])
            {
                queue[rear] = neighbor;
                rear++;
                visited[neighbor] = true;
                parent[neighbor] = current;
            }
        }
    }

    delete[] visited;
    delete[] queue;
}

// Recursive DFS based on lab task2.cpp. Time complexity: O(V + E) using adjacency lists.
void GraphAlgorithms::dfs(Graph* graph, int current, bool* visited,
    int* order, int& orderCount, int* parent, int parentVertex) const
{
    if (graph == nullptr || visited == nullptr || order == nullptr || parent == nullptr)
    {
        return;
    }

    visited[current] = true;
    parent[current] = parentVertex;
    order[orderCount] = current;
    orderCount++;

    int deg = graph->getNeighbourCount(current);
    for (int i = 0; i < deg; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            dfs(graph, adjVertex, visited, order, orderCount, parent, current);
        }
    }
}

// Wrapper matching task2.cpp startDFS. Time complexity: O(V + E).
void GraphAlgorithms::startDfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const
{
    order = nullptr;
    parent = nullptr;
    orderCount = 0;

    if (graph == nullptr || !graph->hasVertex(start))
    {
        return;
    }

    int vertices = graph->getVertexCount();
    bool* visited = new bool[vertices];
    order = new int[vertices];
    parent = new int[vertices];

    for (int i = 0; i < vertices; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    dfs(graph, start, visited, order, orderCount, parent, -1);

    delete[] visited;
}

void GraphAlgorithms::dfsMarkComponent(Graph* graph, int current, bool* visited, int* componentId, int compId) const
{
    visited[current] = true;
    componentId[current] = compId;

    int deg = graph->getNeighbourCount(current);
    for (int i = 0; i < deg; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            dfsMarkComponent(graph, adjVertex, visited, componentId, compId);
        }
    }
}

// Connected components based on lab task2.cpp findConnectedComponents. Time complexity: O(V + E).
int GraphAlgorithms::findComponents(Graph* graph, int*& componentId) const
{
    componentId = nullptr;

    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return 0;
    }

    int vertices = graph->getVertexCount();
    bool* visited = new bool[vertices];
    componentId = new int[vertices];

    for (int i = 0; i < vertices; i++)
    {
        visited[i] = false;
        componentId[i] = -1;
    }

    int componentCount = 0;
    for (int i = 0; i < vertices; i++)
    {
        if (!visited[i])
        {
            dfsMarkComponent(graph, i, visited, componentId, componentCount);
            componentCount++;
        }
    }

    delete[] visited;
    return componentCount;
}

// Simple recursive DFS cycle check for undirected graphs.
// Assumes no parallel edges (Graph::addToAdjList deduplicates neighbours). Time complexity: O(V + E).
bool GraphAlgorithms::dfsHasCycle(Graph* graph, int current, bool* visited, int parentVertex) const
{
    visited[current] = true;

    int deg = graph->getNeighbourCount(current);
    for (int i = 0; i < deg; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            if (dfsHasCycle(graph, adjVertex, visited, current))
            {
                return true;
            }
        }
        else if (adjVertex != parentVertex)
        {
            return true;
        }
    }

    return false;
}

// Checks every component for an undirected cycle in O(V + E). Assumes no parallel edges.
bool GraphAlgorithms::hasCycle(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int vertices = graph->getVertexCount();
    bool* visited = new bool[vertices];
    for (int i = 0; i < vertices; i++)
    {
        visited[i] = false;
    }

    bool foundCycle = false;
    for (int i = 0; i < vertices; i++)
    {
        if (!visited[i])
        {
            if (dfsHasCycle(graph, i, visited, -1))
            {
                foundCycle = true;
                break;
            }
        }
    }

    delete[] visited;
    return foundCycle;
}

// Dijkstra's algorithm based on Shortest_path_Graph slide 14.
// Using MinHeap with lazy outdated-entry skipping gives O((V + E) log V) time (manual Section 5).
bool GraphAlgorithms::dijkstra(Graph* graph, int source, int* dist, int* previous) const
{
    if (graph == nullptr || dist == nullptr || previous == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    // Reject any graph containing a negative street cost before running Dijkstra
    for (int i = 0; i < E; i++)
    {
        if (graph->getEdge(i).weight < 0)
        {
            cout << "Dijkstra error: negative street cost is not allowed." << endl;
            return false;
        }
    }

    bool* settled = new bool[V];

    // Slide 14 lines 2-4: initialize all distances to infinity and previous to undefined (-1)
    for (int v = 0; v < V; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
        settled[v] = false;
    }

    // Slide 14 line 5: distance from source to itself is 0
    dist[source] = 0;

    // Slide 14 line 6: place source into MinHeap priority queue Q with distance 0
    MinHeap pq;
    pq.push(source, 0);

    // Slide 14 line 7: repeat while Q is not empty
    while (!pq.isEmpty())
    {
        // Slide 14 lines 8-9: extract node u in Q with smallest dist[] and remove it from Q
        int u = -1;
        int uDist = INF;
        pq.popMin(u, uDist);

        // Skip outdated heap entries for vertices already settled
        if (settled[u])
        {
            continue;
        }
        settled[u] = true;

        // Slide 14 line 10: inspect each outgoing neighbor v of u
        int outCount = graph->getOutCount(u);
        for (int i = 0; i < outCount; i++)
        {
            int v = graph->getOutNeighbour(u, i);
            int edgeIdx = graph->getOutEdgeIndex(u, i);
            int w = graph->getEdge(edgeIdx).weight;

            // Slide 14 line 11: compute candidate distance alt = dist[u] + dist_between(u, v)
            int alt = dist[u] + w;

            // Slide 14 lines 12-14: relax (u, v) if alt improves dist[v]
            if (alt < dist[v])
            {
                dist[v] = alt;
                previous[v] = u;
                pq.push(v, dist[v]);
            }
        }
    }

    delete[] settled;
    return true;
}

// Bellman-Ford algorithm based on Shortest_path_Graph slide 21.
// Runs exactly V - 1 passes over the edge array in order, plus 1 negative-cycle check pass. Time: O(V * E).
bool GraphAlgorithms::bellmanFord(Graph* graph, int source, int* dist, int* previous) const
{
    if (graph == nullptr || dist == nullptr || previous == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    // Slide 21 line 1: initialize all distances to infinity and previous to undefined (-1)
    for (int v = 0; v < V; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
    }

    // Slide 21 line 2: set source distance to 0
    dist[source] = 0;

    // Slide 21 lines 3-5: relax every edge in edge-list order for exactly V - 1 passes (no early exit)
    for (int i = 1; i <= V - 1; i++)
    {
        for (int eIdx = 0; eIdx < E; eIdx++)
        {
            Edge e = graph->getEdge(eIdx);
            int u = e.from;
            int v = e.to;
            int w = e.weight;

            // Skip unreachable u so INF + w cannot overflow or relax unreachable components
            if (dist[u] != INF)
            {
                int alt = dist[u] + w;
                if (alt < dist[v])
                {
                    dist[v] = alt;
                    previous[v] = u;
                }
            }

            // If undirected, also check the reverse direction (v -> u)
            if (!e.directed && dist[v] != INF)
            {
                int alt = dist[v] + w;
                if (alt < dist[u])
                {
                    dist[u] = alt;
                    previous[u] = v;
                }
            }
        }
    }

    // Slide 21 lines 6-7: Negative Cycle Step (check if any reachable edge can still relax)
    for (int eIdx = 0; eIdx < E; eIdx++)
    {
        Edge e = graph->getEdge(eIdx);
        int u = e.from;
        int v = e.to;
        int w = e.weight;

        if (dist[u] != INF && dist[u] + w < dist[v])
        {
            return true;
        }
        if (!e.directed && dist[v] != INF && dist[v] + w < dist[u])
        {
            return true;
        }
    }

    return false;
}

// Plain minimum helper (no <algorithm> header)
int minOf(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

// ===================== CutResult =====================

void CutResult::initEmpty()
{
    vertexCount = 0;
    edgeCount = 0;
    disc = nullptr;
    low = nullptr;
    parent = nullptr;
    isBridge = nullptr;
    isCutVertex = nullptr;
    eventKind = nullptr;
    eventVertex = nullptr;
    eventCount = 0;
    timer = 0;
}

void CutResult::clear()
{
    delete[] disc;
    disc = nullptr;

    delete[] low;
    low = nullptr;

    delete[] parent;
    parent = nullptr;

    delete[] isBridge;
    isBridge = nullptr;

    delete[] isCutVertex;
    isCutVertex = nullptr;

    delete[] eventKind;
    eventKind = nullptr;

    delete[] eventVertex;
    eventVertex = nullptr;

    vertexCount = 0;
    edgeCount = 0;
    eventCount = 0;
    timer = 0;
}

void CutResult::allocate(int newVertices, int newEdges)
{
    clear();
    if (newVertices <= 0)
    {
        return;
    }

    vertexCount = newVertices;
    edgeCount = (newEdges > 0) ? newEdges : 0;

    disc = new int[vertexCount];
    low = new int[vertexCount];
    parent = new int[vertexCount];
    isCutVertex = new bool[vertexCount];
    eventKind = new int[2 * vertexCount];
    eventVertex = new int[2 * vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        disc[i] = -1;
        low[i] = -1;
        parent[i] = -1;
        isCutVertex[i] = false;
    }

    for (int i = 0; i < 2 * vertexCount; i++)
    {
        eventKind[i] = EVENT_DISCOVER;
        eventVertex[i] = -1;
    }

    if (edgeCount > 0)
    {
        isBridge = new bool[edgeCount];
        for (int i = 0; i < edgeCount; i++)
        {
            isBridge[i] = false;
        }
    }

    eventCount = 0;
    timer = 0;
}

void CutResult::copyFrom(const CutResult& other)
{
    if (other.vertexCount <= 0)
    {
        return;
    }

    allocate(other.vertexCount, other.edgeCount);
    eventCount = other.eventCount;
    timer = other.timer;

    for (int i = 0; i < vertexCount; i++)
    {
        disc[i] = other.disc[i];
        low[i] = other.low[i];
        parent[i] = other.parent[i];
        isCutVertex[i] = other.isCutVertex[i];
    }

    for (int i = 0; i < edgeCount; i++)
    {
        isBridge[i] = other.isBridge[i];
    }

    for (int i = 0; i < 2 * vertexCount; i++)
    {
        eventKind[i] = other.eventKind[i];
        eventVertex[i] = other.eventVertex[i];
    }
}

CutResult& CutResult::operator=(const CutResult& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

CutResult::~CutResult()
{
    clear();
}

void CutResult::addEvent(int kind, int v)
{
    if (eventKind == nullptr || eventVertex == nullptr)
    {
        return;
    }
    if (eventCount < 2 * vertexCount)
    {
        eventKind[eventCount] = kind;
        eventVertex[eventCount] = v;
        eventCount++;
    }
}

int CutResult::getVertexCount() const
{
    return vertexCount;
}

int CutResult::getEdgeCount() const
{
    return edgeCount;
}

int CutResult::getDisc(int v) const
{
    if (disc == nullptr || v < 0 || v >= vertexCount)
    {
        return -1;
    }
    return disc[v];
}

int CutResult::getLow(int v) const
{
    if (low == nullptr || v < 0 || v >= vertexCount)
    {
        return -1;
    }
    return low[v];
}

int CutResult::getParent(int v) const
{
    if (parent == nullptr || v < 0 || v >= vertexCount)
    {
        return -1;
    }
    return parent[v];
}

bool CutResult::getIsBridge(int e) const
{
    if (isBridge == nullptr || e < 0 || e >= edgeCount)
    {
        return false;
    }
    return isBridge[e];
}

bool CutResult::getIsCutVertex(int v) const
{
    if (isCutVertex == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    return isCutVertex[v];
}

int CutResult::getEventKind(int index) const
{
    if (eventKind == nullptr || index < 0 || index >= eventCount)
    {
        return EVENT_DISCOVER;
    }
    return eventKind[index];
}

int CutResult::getEventVertex(int index) const
{
    if (eventVertex == nullptr || index < 0 || index >= eventCount)
    {
        return -1;
    }
    return eventVertex[index];
}

int CutResult::getEventCount() const
{
    return eventCount;
}

int CutResult::getTimer() const
{
    return timer;
}

// ===================== FlowResult =====================

void FlowResult::initEmpty()
{
    vertexCount = 0;
    flow = nullptr;
    cutSet = nullptr;
    maxFlow = 0;
}

void FlowResult::clear()
{
    if (flow != nullptr)
    {
        for (int i = 0; i < vertexCount; i++)
        {
            delete[] flow[i];
            flow[i] = nullptr;
        }
        delete[] flow;
        flow = nullptr;
    }

    delete[] cutSet;
    cutSet = nullptr;

    vertexCount = 0;
    maxFlow = 0;
}

void FlowResult::allocate(int newVertices)
{
    clear();
    if (newVertices <= 0)
    {
        return;
    }

    vertexCount = newVertices;
    flow = new int*[vertexCount];
    cutSet = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        cutSet[i] = false;
        flow[i] = new int[vertexCount];
        for (int j = 0; j < vertexCount; j++)
        {
            flow[i][j] = 0;
        }
    }

    maxFlow = 0;
}

void FlowResult::copyFrom(const FlowResult& other)
{
    if (other.vertexCount <= 0)
    {
        return;
    }

    allocate(other.vertexCount);
    maxFlow = other.maxFlow;

    for (int i = 0; i < vertexCount; i++)
    {
        cutSet[i] = other.cutSet[i];
        for (int j = 0; j < vertexCount; j++)
        {
            flow[i][j] = other.flow[i][j];
        }
    }
}

FlowResult& FlowResult::operator=(const FlowResult& other)
{
    if (this == &other)
    {
        return *this;
    }
    clear();
    copyFrom(other);
    return *this;
}

FlowResult::~FlowResult()
{
    clear();
}

int FlowResult::getVertexCount() const
{
    return vertexCount;
}

int FlowResult::getFlow(int u, int v) const
{
    if (flow == nullptr || u < 0 || u >= vertexCount || v < 0 || v >= vertexCount)
    {
        return 0;
    }
    return flow[u][v];
}

bool FlowResult::isInCut(int v) const
{
    if (cutSet == nullptr || v < 0 || v >= vertexCount)
    {
        return false;
    }
    return cutSet[v];
}

int FlowResult::getMaxFlow() const
{
    return maxFlow;
}

// ===================== Bridges & Articulation Points =====================

// Recursive DFS computing discovery and low-link times in O(V + E).
// Assumes no parallel streets (same as Level 1.2 cycle code).
void GraphAlgorithms::visitLowLink(Graph* graph, int u, int parentVertex, CutResult& result) const
{
    // Record when this district was reached and its initial lowest reachable number
    result.disc[u] = result.timer;
    result.low[u] = result.timer;
    result.timer++;
    result.addEvent(EVENT_DISCOVER, u);
    int children = 0;

    int deg = graph->getNeighbourCount(u);
    for (int i = 0; i < deg; i++)
    {
        int v = graph->getNeighbour(u, i);
        int e = graph->getOutEdgeIndex(u, i);

        // Do not walk back along the street we arrived on
        if (v == parentVertex)
        {
            continue;
        }

        // Unnumbered neighbour: follow tree street deeper
        if (result.disc[v] == -1)
        {
            children++;
            result.parent[v] = u;
            visitLowLink(graph, v, u, result);
            result.low[u] = minOf(result.low[u], result.low[v]);

            // Street (u, v) is a bridge when v's subtree cannot reach u or higher
            if (result.low[v] > result.disc[u] && e >= 0 && e < result.edgeCount)
            {
                result.isBridge[e] = true;
            }

            // Non-root district u is a cut vertex when a child subtree cannot bypass u
            if (parentVertex != -1 && result.low[v] >= result.disc[u])
            {
                result.isCutVertex[u] = true;
            }
        }
        else
        {
            // Back street to an already numbered district lowers u's low-link value
            result.low[u] = minOf(result.low[u], result.disc[v]);
        }
    }

    // The starting district of a DFS tree is a cut vertex only if it has at least two DFS children
    if (parentVertex == -1 && children >= 2)
    {
        result.isCutVertex[u] = true;
    }
    result.addEvent(EVENT_FINISH, u);
}

// Runs low-link DFS across every connected component so disconnected graphs also work.
// Assumes no parallel streets (same as Level 1.2 cycle code). Time complexity: O(V + E).
void GraphAlgorithms::findCutPoints(Graph* graph, CutResult& result) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    result.allocate(V, E);

    for (int i = 0; i < V; i++)
    {
        if (result.disc[i] == -1)
        {
            visitLowLink(graph, i, -1, result);
        }
    }
}

// ===================== Edmonds-Karp Maximum Flow =====================

// Edmonds-Karp maximum flow using BFS (shaped like task1.cpp) over an adjacency residual matrix.
// Matrix version: each BFS scans the V x V residual matrix in O(V * V), instead of O(V * E^2) with adjacency lists.
// Assumes no pair of opposite directed streets in the input network.
int GraphAlgorithms::edmondsKarp(Graph* graph, int source, int sink, FlowResult& result) const
{
    if (graph == nullptr || !graph->hasVertex(source) || !graph->hasVertex(sink) || source == sink)
    {
        return 0;
    }

    int n = graph->getVertexCount();
    int E = graph->getEdgeCount();
    result.allocate(n);

    // Build capacity and residual matrices from the graph's streets (reverse entries start at 0)
    int** capacity = new int*[n];
    int** residual = new int*[n];
    for (int i = 0; i < n; i++)
    {
        capacity[i] = new int[n];
        residual[i] = new int[n];
        for (int j = 0; j < n; j++)
        {
            capacity[i][j] = 0;
            residual[i][j] = 0;
        }
    }

    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (e.from >= 0 && e.from < n && e.to >= 0 && e.to < n && e.capacity > 0)
        {
            capacity[e.from][e.to] = capacity[e.from][e.to] + e.capacity;
            residual[e.from][e.to] = residual[e.from][e.to] + e.capacity;
            if (!e.directed && e.from != e.to)
            {
                capacity[e.to][e.from] = capacity[e.to][e.from] + e.capacity;
                residual[e.to][e.from] = residual[e.to][e.from] + e.capacity;
            }
        }
    }

    int* parent = new int[n];
    bool* visited = new bool[n];
    int* queue = new int[n];
    int flowValue = 0;

    while (true)
    {
        // BFS from source over streets with positive residual capacity (task1.cpp queue shape)
        for (int i = 0; i < n; i++)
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

            for (int v = 0; v < n; v++)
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

        // Stop when no augmenting path reaches the sink
        if (!visited[sink])
        {
            break;
        }

        // Find the smallest residual capacity (bottleneck) along the augmenting path
        int bottleneck = INF;
        for (int v = sink; v != source; v = parent[v])
        {
            bottleneck = minOf(bottleneck, residual[parent[v]][v]);
        }

        // Push flow along the path and update both forward and reverse residual entries
        for (int v = sink; v != source; v = parent[v])
        {
            residual[parent[v]][v] = residual[parent[v]][v] - bottleneck;
            residual[v][parent[v]] = residual[v][parent[v]] + bottleneck;
        }

        flowValue = flowValue + bottleneck;
    }

    // Store final max flow, minimum cut source side (last BFS visited[]), and street flow values
    result.maxFlow = flowValue;
    for (int i = 0; i < n; i++)
    {
        result.cutSet[i] = visited[i];
        for (int j = 0; j < n; j++)
        {
            if (capacity[i][j] > 0)
            {
                int used = capacity[i][j] - residual[i][j];
                result.flow[i][j] = (used > 0) ? used : 0;
            }
            else
            {
                result.flow[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        delete[] capacity[i];
        delete[] residual[i];
    }
    delete[] capacity;
    delete[] residual;
    delete[] parent;
    delete[] visited;
    delete[] queue;

    return flowValue;
}
