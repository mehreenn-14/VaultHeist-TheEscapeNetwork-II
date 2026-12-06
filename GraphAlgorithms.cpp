#include "GraphAlgorithms.h"
#include "MinHeap.h"
#include <iostream>
#include <string>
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

UnionFind::UnionFind(int n)
{
    size = (n > 0) ? n : 0;
    int allocSize = (size > 0) ? size : 1;
    parent = new int[allocSize];
    rank = new int[allocSize];
    for (int i = 0; i < size; i++)
    {
        parent[i] = i;
        rank[i] = 1;
    }
}

UnionFind::~UnionFind()
{
    delete[] parent;
    delete[] rank;
}

// find set root with path compression
int UnionFind::find(int x)
{
    if (x < 0 || x >= size)
    {
        return -1;
    }
    if (parent[x] != x)
    {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

// merge two sets by rank, returning false if already connected
bool UnionFind::unionSets(int a, int b)
{
    int roota = find(a);
    int rootb = find(b);
    if (roota == -1 || rootb == -1 || roota == rootb)
    {
        return false;
    }

    if (rank[roota] < rank[rootb])
    {
        parent[roota] = rootb;
    }
    else if (rank[roota] > rank[rootb])
    {
        parent[rootb] = roota;
    }
    else
    {
        parent[rootb] = roota;
        rank[roota]++;
    }
    return true;
}

static void mergeHalves(Edge* edges, Edge* temp, int lo, int mid, int hi)
{
    int i = lo;
    int j = mid;
    int k = lo;
    while (i < mid && j < hi)
    {
        if (edges[i].weight <= edges[j].weight)
        {
            temp[k] = edges[i];
            i = i + 1;
        }
        else
        {
            temp[k] = edges[j];
            j = j + 1;
        }
        k = k + 1;
    }
    while (i < mid) { temp[k] = edges[i]; i = i + 1; k = k + 1; }
    while (j < hi) { temp[k] = edges[j]; j = j + 1; k = k + 1; }
    for (int x = lo; x < hi; x++)
    {
        edges[x] = temp[x];
    }
}

static void mergeSortRange(Edge* edges, Edge* temp, int lo, int hi)
{
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortRange(edges, temp, lo, mid);
    mergeSortRange(edges, temp, mid, hi);
    mergeHalves(edges, temp, lo, mid, hi);
}

// stable merge sort on edges by weight
void mergeSortEdges(Edge* edges, int m)
{
    if (edges == nullptr || m < 2) return;
    Edge* temp = new Edge[m];
    mergeSortRange(edges, temp, 0, m);
    delete[] temp;
}

// Kruskal MST using sorted edges and Union-Find
bool runKruskal(const Graph& g, MSTResult& result, StepLog& log)
{
    int m = g.getEdgeCount();
    int n = g.getVertexCount();

    Edge* edges = new Edge[m > 0 ? m : 1];
    for (int i = 0; i < m; i++)
    {
        edges[i] = g.getEdge(i);
    }

    mergeSortEdges(edges, m);

    UnionFind uf(n);
    result.reset(m);

    int totalCost = 0;
    int count = 0;

    for (int i = 0; i < m; i++)
    {
        int u = edges[i].from;
        int v = edges[i].to;
        int w = edges[i].weight;

        if (uf.unionSets(u, v))
        {
            log.add(Step::ACCEPT_EDGE, edges[i].id, -1, w,
                to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " ACCEPT");
            result.edgeIds[result.edgeCount] = edges[i].id;
            result.edgeCount = result.edgeCount + 1;
            totalCost = totalCost + w;
            count = count + 1;
            if (n > 0 && count == n - 1)
            {
                break;
            }
        }
        else
        {
            log.add(Step::REJECT_EDGE, edges[i].id, -1, w,
                to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " REJECT");
        }
    }

    result.totalWeight = totalCost;
    result.isSpanningTree = (n > 0 && count == n - 1);
    log.add(Step::DONE, -1, -1, totalCost, "Total Cost = " + to_string(totalCost));

    delete[] edges;
    return result.isSpanningTree;
}

static void pushCrossingEdges(const Graph& g, int u, const bool* visited, MinHeap& heap)
{
    int outCount = g.getOutCount(u);
    for (int i = 0; i < outCount; i++)
    {
        int neighbor = g.getOutNeighbour(u, i);
        if (!visited[neighbor])
        {
            int edgeIdx = g.getOutEdgeIndex(u, i);
            HeapItem item;
            item.weight = g.getEdge(edgeIdx).weight;
            item.edgeId = edgeIdx;
            item.vertex = neighbor;
            heap.push(item);
        }
    }
}

// Prim MST growing outward from startVertex with a min-heap
bool runPrim(const Graph& g, int startVertex, MSTResult& result, StepLog& log)
{
    int m = g.getEdgeCount();
    int n = g.getVertexCount();

    result.reset(m);
    if (startVertex < 0 || startVertex >= n)
    {
        return false;
    }

    bool* visited = new bool[n];
    for (int i = 0; i < n; i++)
    {
        visited[i] = false;
    }

    visited[startVertex] = true;
    log.add(Step::ADD_VERTEX, startVertex, -1, 0, "Start from node " + to_string(startVertex));
    int totalCost = 0;
    int count = 0;

    MinHeap heap;
    pushCrossingEdges(g, startVertex, visited, heap);

    while (count < n - 1)
    {
        HeapItem best;
        bool found = false;
        while (heap.pop(best))
        {
            if (!visited[best.vertex])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            break;
        }

        int minIndex = best.edgeId;
        Edge chosenEdge = g.getEdge(minIndex);
        int u = chosenEdge.from;
        int v = chosenEdge.to;
        int w = chosenEdge.weight;

        log.add(Step::ACCEPT_EDGE, chosenEdge.id, -1, w,
            to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " ACCEPT");
        result.edgeIds[result.edgeCount] = chosenEdge.id;
        result.edgeCount = result.edgeCount + 1;
        totalCost = totalCost + w;
        count = count + 1;

        int newVertex = best.vertex;
        visited[newVertex] = true;
        log.add(Step::ADD_VERTEX, newVertex, minIndex, 0,
            "Node " + to_string(newVertex) + " joins the tree");

        pushCrossingEdges(g, newVertex, visited, heap);
    }

    result.totalWeight = totalCost;
    result.isSpanningTree = (count == n - 1);
    if (result.isSpanningTree)
    {
        log.add(Step::DONE, -1, -1, totalCost, "Total Cost = " + to_string(totalCost));
    }
    else
    {
        log.add(Step::DONE, -1, -1, totalCost,
            "No crossing edge left - graph is disconnected, tree is incomplete (Total Cost = " + to_string(totalCost) + ")");
    }

    delete[] visited;
    return result.isSpanningTree;
}

// Kahn topological sort with cycle detection on directed graphs
bool runKahn(const Graph& g, TopoResult& result, StepLog& log)
{
    int n = g.getVertexCount();
    int m = g.getEdgeCount();

    result.reset(n);

    int* indegree = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++)
    {
        indegree[i] = 0;
    }

    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (!e.directed)
        {
            result.hasCycle = true;
            log.add(Step::CYCLE_FOUND, -1, -1, 0,
                "Impossible! Topological sort requires a directed graph.");
            delete[] indegree;
            return false;
        }
        if (e.to >= 0 && e.to < n)
        {
            indegree[e.to] = indegree[e.to] + 1;
        }
    }
    for (int i = 0; i < n; i++)
    {
        log.add(Step::INDEGREE, i, -1, indegree[i],
            "Indegree of " + to_string(i) + " = " + to_string(indegree[i]));
    }

    int* q = new int[n > 0 ? n : 1];
    int front = 0;
    int rear = 0;

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q[rear] = i;
            rear = rear + 1;
            log.add(Step::ENQUEUE, i, -1, 0, "Queue <- " + to_string(i));
        }
    }

    int* answer = result.order;
    int count = 0;

    while (front < rear)
    {
        int u = q[front];
        front = front + 1;

        answer[count] = u;
        count = count + 1;
        log.add(Step::DEQUEUE, u, -1, 0, "Place " + to_string(u) + " in order");

        int outCount = g.getOutCount(u);
        for (int idx = 0; idx < outCount; idx++)
        {
            int edgeIdx = g.getOutEdgeIndex(u, idx);
            Edge e = g.getEdge(edgeIdx);
            if (e.directed && e.from == u)
            {
                int v = e.to;
                indegree[v] = indegree[v] - 1;
                log.add(Step::INDEGREE, v, u, indegree[v],
                    "Indegree of " + to_string(v) + " drops to " + to_string(indegree[v]));

                if (indegree[v] == 0)
                {
                    q[rear] = v;
                    rear = rear + 1;
                    log.add(Step::ENQUEUE, v, -1, 0, "Queue <- " + to_string(v));
                }
            }
        }
    }

    result.count = count;

    if (count < n)
    {
        result.hasCycle = true;
        log.add(Step::CYCLE_FOUND, -1, -1, count, "Impossible! Cycle exists.");
    }
    else
    {
        result.hasCycle = false;
        log.add(Step::DONE, -1, -1, count, "Valid order found.");
    }

    delete[] indegree;
    delete[] q;
    return !result.hasCycle;
}

// BFS 2-coloring across all components to test if graph is bipartite
bool runBipartiteCheck(const Graph& g, BipartiteResult& result, StepLog& log)
{
    int n = g.getVertexCount();
    int m = g.getEdgeCount();

    result.reset(n);

    int* offset = new int[n + 1];
    for (int i = 0; i <= n; i++) offset[i] = 0;
    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (e.from >= 0 && e.from < n && e.to >= 0 && e.to < n)
        {
            offset[e.from + 1]++;
            offset[e.to + 1]++;
        }
    }
    for (int i = 0; i < n; i++) offset[i + 1] = offset[i + 1] + offset[i];

    int* fill = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++) fill[i] = offset[i];

    int* nbr = new int[2 * m > 0 ? 2 * m : 1];
    int* nbrEdge = new int[2 * m > 0 ? 2 * m : 1];
    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (e.from >= 0 && e.from < n && e.to >= 0 && e.to < n)
        {
            nbr[fill[e.from]] = e.to;
            nbrEdge[fill[e.from]] = i;
            fill[e.from]++;

            nbr[fill[e.to]] = e.from;
            nbrEdge[fill[e.to]] = i;
            fill[e.to]++;
        }
    }

    int* color = result.color;
    int* q = new int[n > 0 ? n : 1];
    int front = 0;
    int rear = 0;

    bool isBipartite = true;

    for (int start = 0; start < n; start++)
    {
        if (!isBipartite)
        {
            break;
        }
        if (color[start] != -1)
        {
            continue;
        }

        color[start] = 0;
        log.add(Step::COLOR_VERTEX, start, -1, 0,
            "Start BFS: node " + to_string(start) + " = Red (0)");
        front = 0;
        rear = 0;
        q[rear] = start;
        rear = rear + 1;

        while (front < rear && isBipartite)
        {
            int u = q[front];
            front = front + 1;

            for (int k = offset[u]; k < offset[u + 1]; k++)
            {
                int v = nbr[k];
                int edgeIdx = nbrEdge[k];

                if (color[v] == -1)
                {
                    color[v] = (color[u] == 0) ? 1 : 0;
                    log.add(Step::COLOR_VERTEX, v, u, color[v],
                        "Node " + to_string(v) + " = " + (color[v] == 0 ? "Red (0)" : "Blue (1)")
                        + " (opposite of " + to_string(u) + ")");
                    q[rear] = v;
                    rear = rear + 1;
                }
                else if (color[v] == color[u])
                {
                    Edge conflictEdge = g.getEdge(edgeIdx);
                    log.add(Step::CONFLICT, conflictEdge.id, -1, color[u],
                        "Conflict! Edge " + to_string(u) + " - " + to_string(v)
                        + " has same colour " + to_string(color[u]));
                    result.conflictEdgeId = conflictEdge.id;
                    isBipartite = false;
                    break;
                }
            }
        }
    }

    result.isBipartite = isBipartite;
    if (isBipartite)
    {
        log.add(Step::DONE, -1, -1, 0, "Bipartite = YES");
    }
    else
    {
        log.add(Step::DONE, -1, -1, 0, "Bipartite = NO, assignment impossible");
    }

    delete[] q;
    delete[] offset;
    delete[] fill;
    delete[] nbr;
    delete[] nbrEdge;
    return isBipartite;
}
