#pragma once

#include "Graph.h"
using namespace std;

const int INF = 1000000000;

class GraphAlgorithms
{
private:
    void dfsMarkComponent(Graph* graph, int current, bool* visited, int* componentId, int compId) const;
    bool dfsHasCycle(Graph* graph, int current, bool* visited, int parentVertex) const;

public:
    GraphAlgorithms()
    {
    }

    // BFS from start in O(V + E). Allocates order and parent with new[]; caller must delete[].
    void bfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const;

    // Recursive DFS helper in O(V + E) matching task2.cpp structure.
    void dfs(Graph* graph, int current, bool* visited, int* order, int& orderCount, int* parent, int parentVertex) const;

    // Convenience wrapper for DFS from start in O(V + E). Allocates order and parent with new[]; caller must delete[].
    void startDfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const;

    // Connected components in O(V + E). Allocates componentId with new[]; caller must delete[]. Returns component count.
    int findComponents(Graph* graph, int*& componentId) const;

    // Undirected cycle detection in O(V + E). Assumes no parallel edges.
    bool hasCycle(Graph* graph) const;

    // Dijkstra shortest paths in O((V + E) log V) using MinHeap (Shortest_path_Graph slide 14).
    // Caller allocates dist[V] and previous[V] with new[]. Returns false if any edge has negative weight.
    bool dijkstra(Graph* graph, int source, int* dist, int* previous) const;

    // Bellman-Ford shortest paths in O(V * E) (Shortest_path_Graph slide 21).
    // Caller allocates dist[V] and previous[V] with new[]. Returns true if a reachable negative cycle exists.
    bool bellmanFord(Graph* graph, int source, int* dist, int* previous) const;
};
