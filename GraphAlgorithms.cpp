#include "GraphAlgorithms.h"
#include "MinHeap.h"
#include <iostream>
using namespace std;

// standard BFS from start using a queue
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

    // visit neighbours level by level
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

// recursive DFS going deep first
void GraphAlgorithms::dfs(Graph* graph, int current, bool* visited,int* order, int& orderCount, int* parent, int parentVertex) const
{
    if (graph == nullptr || visited == nullptr || order == nullptr || parent == nullptr)
    {
        return;
    }

    visited[current] = true;
    parent[current] = parentVertex;
    order[orderCount] = current;
    orderCount++;

    int degree = graph->getNeighbourCount(current);
    for (int i = 0; i < degree; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            dfs(graph, adjVertex, visited, order, orderCount, parent, current);
        }
    }
}

// setup arrays and start DFS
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

// mark all nodes in the same component
void GraphAlgorithms::dfsMarkComponent(Graph* graph, int current, bool* visited, int* componentId, int compId) const
{
    visited[current] = true;
    componentId[current] = compId;

    int degree = graph->getNeighbourCount(current);
    for (int i = 0; i < degree; i++)
    {
        int adjVertex = graph->getNeighbour(current, i);
        if (!visited[adjVertex])
        {
            dfsMarkComponent(graph, adjVertex, visited, componentId, compId);
        }
    }
}

// count and label each connected component
int GraphAlgorithms::findConnectedComponents(Graph* graph, int*& componentId) const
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

// check if we hit a visited node that isnt our parent
bool GraphAlgorithms::dfsHasCycle(Graph* graph, int current, bool* visited, int parentVertex) const
{
    visited[current] = true;

    int degree = graph->getNeighbourCount(current);
    for (int i = 0; i < degree; i++)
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

// check every component for a cycle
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

// shortest paths with min-heap, non-negative weights only
bool GraphAlgorithms::dijkstra(Graph* graph, int source, int* dist, int* previous) const
{
    if (graph == nullptr || dist == nullptr || previous == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    // stop if any edge has a negative weight
    for (int i = 0; i < E; i++)
    {
        if (graph->getEdge(i).weight < 0)
        {
            cout << "Dijkstra error: negative street cost is not allowed." << endl;
            return false;
        }
    }

    bool* settled = new bool[V];

    for (int v = 0; v < V; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
        settled[v] = false;
    }

    // distance from source to itself is 0
    dist[source] = 0;

    MinHeap pq;
    pq.push(source, 0);

    while (!pq.isEmpty())
    {
        int u = -1;
        int uDist = INF;
        pq.popMin(u, uDist);

        // skip if this node is already finalized
        if (settled[u])
        {
            continue;
        }
        settled[u] = true;

        // try to improve distance to each neighbour
        int outCount = graph->getOutCount(u);
        for (int i = 0; i < outCount; i++)
        {
            int v = graph->getOutNeighbour(u, i);
            int edgeIdx = graph->getOutEdgeIndex(u, i);
            int w = graph->getEdge(edgeIdx).weight;

            int alt = dist[u] + w;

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

// relax all edges V-1 times, then check for negative cycle
bool GraphAlgorithms::bellmanFord(Graph* graph, int source, int* dist, int* previous) const
{
    if (graph == nullptr || dist == nullptr || previous == nullptr || !graph->hasVertex(source))
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    for (int v = 0; v < V; v++)
    {
        dist[v] = INF;
        previous[v] = -1;
    }

    dist[source] = 0;

    // relax every edge V-1 times
    for (int i = 1; i <= V - 1; i++)
    {
        for (int eIdx = 0; eIdx < E; eIdx++)
        {
            Edge e = graph->getEdge(eIdx);
            int u = e.from;
            int v = e.to;
            int w = e.weight;

            if (dist[u] != INF)
            {
                int alt = dist[u] + w;
                if (alt < dist[v])
                {
                    dist[v] = alt;
                    previous[v] = u;
                }
            }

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

    // extra pass to catch negative cycles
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

int minOf(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

// ===================== CutResult =====================

void CutResult::initializeEmpty()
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

void FlowResult::initializeEmpty()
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

// DFS for bridges and cut vertices using disc and low times
void GraphAlgorithms::visitLowLink(Graph* graph, int u, int parentVertex, CutResult& result) const
{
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

        // skip edge back to parent
        if (v == parentVertex)
        {
            continue;
        }

        // unvisited neighbour, go deeper and update low
        if (result.disc[v] == -1)
        {
            children++;
            result.parent[v] = u;
            visitLowLink(graph, v, u, result);
            result.low[u] = minOf(result.low[u], result.low[v]);

            // bridge if child subtree cant reach u or above
            if (result.low[v] > result.disc[u] && e >= 0 && e < result.edgeCount)
            {
                result.isBridge[e] = true;
            }

            // cut vertex if child cant bypass u
            if (parentVertex != -1 && result.low[v] >= result.disc[u])
            {
                result.isCutVertex[u] = true;
            }
        }
        else
        {
            // back-edge found, update low time
            result.low[u] = minOf(result.low[u], result.disc[v]);
        }
    }

    // root is a cut vertex if it has 2 or more children
    if (parentVertex == -1 && children >= 2)
    {
        result.isCutVertex[u] = true;
    }
    result.addEvent(EVENT_FINISH, u);
}

// find all bridges and cut vertices in every component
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

// max flow using BFS to pick shortest augmenting paths
int GraphAlgorithms::edmondsKarp(Graph* graph, int source, int sink, FlowResult& result) const
{
    if (graph == nullptr || !graph->hasVertex(source) || !graph->hasVertex(sink) || source == sink)
    {
        return 0;
    }

    int n = graph->getVertexCount();
    int E = graph->getEdgeCount();
    result.allocate(n);

    // fill capacity and residual matrices from edges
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
        // BFS for shortest path with remaining capacity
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

        if (!visited[sink])
        {
            break;
        }

        // find smallest remaining capacity along the path
        int bottleneck = INF;
        for (int v = sink; v != source; v = parent[v])
        {
            bottleneck = minOf(bottleneck, residual[parent[v]][v]);
        }

        // push flow forward and add reverse capacity
        for (int v = sink; v != source; v = parent[v])
        {
            residual[parent[v]][v] = residual[parent[v]][v] - bottleneck;
            residual[v][parent[v]] = residual[v][parent[v]] + bottleneck;
        }

        flowValue = flowValue + bottleneck;
    }

    // save final max flow, cut side, and flow per edge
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
