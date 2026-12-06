#pragma once

#include "Graph.h"
using namespace std;

const int INF = 1000000000;

// DFS replay event codes for bridges and articulation points (plain const int, no enums)
const int EVENT_DISCOVER = 0;
const int EVENT_FINISH = 1;

int minOf(int a, int b);

class CutResult
{
private:
    void initializeEmpty();
    void clear();
    void copyFrom(const CutResult& other);

public:
    int vertexCount;
    int edgeCount;
    int* disc;
    int* low;
    int* parent;
    bool* isBridge;
    bool* isCutVertex;
    int* eventKind;
    int* eventVertex;
    int eventCount;
    int timer;

    CutResult()
    {
        initializeEmpty();
    }

    CutResult(int newVertices, int newEdges)
    {
        initializeEmpty();
        allocate(newVertices, newEdges);
    }

    CutResult(const CutResult& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    CutResult& operator=(const CutResult& other);
    ~CutResult();

    void allocate(int newVertices, int newEdges);
    void addEvent(int kind, int v);

    int getVertexCount() const;
    int getEdgeCount() const;
    int getDisc(int v) const;
    int getLow(int v) const;
    int getParent(int v) const;
    bool getIsBridge(int e) const;
    bool getIsCutVertex(int v) const;
    int getEventKind(int index) const;
    int getEventVertex(int index) const;
    int getEventCount() const;
    int getTimer() const;
};

class FlowResult
{
private:
    void initializeEmpty();
    void clear();
    void copyFrom(const FlowResult& other);

public:
    int vertexCount;
    int** flow;
    bool* cutSet;
    int maxFlow;

    FlowResult()
    {
        initializeEmpty();
    }

    FlowResult(int newVertices)
    {
        initializeEmpty();
        allocate(newVertices);
    }

    FlowResult(const FlowResult& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    FlowResult& operator=(const FlowResult& other);
    ~FlowResult();

    void allocate(int newVertices);

    int getVertexCount() const;
    int getFlow(int u, int v) const;
    bool isInCut(int v) const;
    int getMaxFlow() const;
};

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
    int findConnectedComponents(Graph* graph, int*& componentId) const;

    // Undirected cycle detection in O(V + E). Assumes no parallel edges.
    bool hasCycle(Graph* graph) const;

    // Dijkstra shortest paths in O((V + E) log V) using MinHeap (Shortest_path_Graph slide 14).
    // Caller allocates dist[V] and previous[V] with new[]. Returns false if any edge has negative weight.
    bool dijkstra(Graph* graph, int source, int* dist, int* previous) const;

    // Bellman-Ford shortest paths in O(V * E) (Shortest_path_Graph slide 21).
    // Caller allocates dist[V] and previous[V] with new[]. Returns true if a reachable negative cycle exists.
    bool bellmanFord(Graph* graph, int source, int* dist, int* previous) const;

    // Bridges and articulation points via DFS discovery and low-link times. Assumes no parallel streets.
    void findCutPoints(Graph* graph, CutResult& result) const;
    void visitLowLink(Graph* graph, int u, int parentVertex, CutResult& result) const;

    // Edmonds-Karp maximum flow using BFS over a residual matrix (each BFS costs O(V * V)).
    int edmondsKarp(Graph* graph, int source, int sink, FlowResult& result) const;
};
