#include "GraphAlgorithms.h"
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
