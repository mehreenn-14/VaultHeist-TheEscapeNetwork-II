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
